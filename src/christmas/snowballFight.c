#include "common.h"

#include "game/snowballFight.h"
#include "game/snowballSprites.h"

#include "system/audio.h"
#include "system/controller.h"
#include "system/cutscene.h"
#include "system/entity.h"
#include "system/globalSprites.h"
#include "system/graphic.h"
#include "system/map.h"
#include "system/mapController.h"
#include "system/math.h"
#include "system/message.h"

#include "game/animals.h"
#include "game/cutscenes.h"
#include "game/game.h"
#include "game/gameAudio.h"
#include "game/gameStatus.h"
#include "game/items.h"
#include "game/level.h"
#include "game/npc.h"
#include "game/player.h"
#include "game/time.h"
#include "game/transition.h"

#include "mainLoop.h"

#include "buffers/buffers.h"

#include "ld_symbols.h"

#include "assetIndices/cutscenes.h"
#include "assetIndices/entities.h"
#include "assetIndices/maps.h"
#include "assetIndices/sfxs.h"
#include "data/animation/entityAnimationScripts/animationLabels/kent.h"
#include "data/animation/entityAnimationScripts/animationLabels/player.h"


#define ROUND_SECONDS 30
#define HITS_TO_WIN 3
#define ROUNDS_TO_WIN 2
#define ROUNDS 3

#define FIELD_LEFT -352.0f
#define FIELD_RIGHT 32.0f
#define FIELD_TOP -140.0f
#define FIELD_BOTTOM 60.0f

#define SNOWBALLS_PER_SCOOP 3
#define SCOOP_STEPS 14
#define SCOOP_REACH 46.0f

#define THROW_STEPS 11
#define THROW_RELEASE 6

#define HIT_STEPS 22
#define PROTECTED_STEPS 45

#define YOUR_BALL_SPEED 10.0f
#define THEIR_BALL_SPEED 7.5f
#define BALL_GRAVITY 0.35f
#define BALL_HEIGHT 32.0f
#define BALL_BODY 16.0f
#define BALL_REACH 280.0f

#define YOUR_BALL_RADIUS 24.0f
#define THEIR_BALL_RADIUS 16.0f
#define BALL_TALL 44.0f


#define AIM_CONE 0.72f
#define AIM_AHEAD 0.8f

typedef struct {
    u16 asset;
    u8 entity;
    u8 heldEntity;
    u16 running;
    u16 aiming;
    u16 throwing;
    u16 laughing;
    f32 speed;
    u8 aimSteps;
    u8 pauseLeast;
    u8 pauseMost;
    u8 scatter;
    u8 aheadChance;
    u8 laughChance;
    f32 near;
    f32 far;
} BoyKind;

static const BoyKind boyKinds[2] = {
    { ENTITY_ASSET_KENT, 30, 26, KENT_ANIMATION_16, KENT_ANIMATION_28, KENT_ANIMATION_36, 24, 5.0f, 15, 45, 100, 24, 30, 0, 80.0f, 150.0f },
    { ENTITY_ASSET_STU, 31, 27, 8, 16, 24, 32, 3.0f, 24, 75, 140, 40, 10, 40, 100.0f, 180.0f },
};

// where everybody starts a round
static const f32 startPlaces[3][2] = { { -112.0f, 0.0f }, { -176.0f, -96.0f }, { -64.0f, -96.0f } };

#define FRAMES_PER_SECOND 60

#define PILES 4

static const f32 pilePlaces[PILES][2] = { { -256.0f, -16.0f }, { -80.0f, 32.0f }, { -224.0f, -112.0f }, { -16.0f, -80.0f } };

#define FIRST_PILE_ENTITY 21
#define PLAYER_HELD_ENTITY 25
#define FIRST_BALL_ENTITY 2
#define BALLS 6

// sprites of the clock, which is only there with the menus
#define SCORE_YOU_SPRITE 0x8A
#define SCORE_BOYS_SPRITE 0x8B
#define TENS_SPRITE 0x8C
#define ONES_SPRITE 0x8D

#define BOYS 2

enum { STANDING, RUNNING, AIMING, THROWING, SCOOPING, LAUGHING, ON_THE_GROUND };

typedef struct {
    u8 state;
    u8 timer;
    u8 pause;
    u8 protection;
    u8 balls;
    u8 stuck;
    u8 direction;
    bool toPile;
    f32 targetX;
    f32 targetZ;
    f32 lastX;
    f32 lastZ;
    f32 velocityX;
    f32 velocityZ;
} Fighter;

typedef struct {
    u8 state;               // 0 nothing, 1 flying, more: steps of the splat left
    u8 owner;
    f32 x, y, z;
    f32 velocityX, velocityY, velocityZ;
} Ball;

u8 gSnowballState;
u8 gSnowballRound;
u8 gSnowballRoundWinner;
u8 gSnowballWinner;
u8 gSnowballPrize;

static Fighter you;
static Fighter boys[BOYS];
static Ball balls[BALLS];

static u8 hits[2];          // landed by the player, and by the boys
static u8 roundsWon[2];
static u16 roundFrames;
static u32 lastFrame;
static u8 shownPictures[4];
static u8 hiddenMessageBoxes;

static f32 square(f32 a) {
    return a * a;
}

static f32 getLength(f32 x, f32 z) {
    return sqrtf(x * x + z * z);
}

static f32 getRandom(f32 least, f32 most) {
    return least + (most - least) * getRandomNumberInRange(0, 1000) / 1000.0f;
}

// the world's direction from one place to another
static u8 getDirection(f32 x, f32 z) {

    static const f32 directionX[8] = { 0.0f, -0.707f, -1.0f, -0.707f, 0.0f, 0.707f, 1.0f, 0.707f };
    static const f32 directionZ[8] = { 1.0f, 0.707f, 0.0f, -0.707f, -1.0f, -0.707f, 0.0f, 0.707f };

    f32 best = -100000.0f;
    f32 dot;
    u8 direction = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        dot = x * directionX[i] + z * directionZ[i];
        if (dot > best) {
            best = dot;
            direction = i;
        }
    }

    return direction;

}

static void face(u16 entity, u8 direction) {
    setEntityDirection(entity, convertWorldDirectionToScreenDirection(direction, MAIN_MAP_INDEX));
}

static bool isInField(f32 x, f32 z) {
    return FIELD_LEFT < x && x < FIELD_RIGHT && FIELD_TOP < z && z < FIELD_BOTTOM;
}

static void putSprite(u16 entity, u16 animation) {

    loadEntity(entity, ENTITY_ASSET_SNOWBALL, TRUE);
    setEntityCollidable(entity, FALSE);
    setEntityTracksCollisions(entity, FALSE);
    setCameraTrackingEntity(entity, FALSE);
    setEntityColor(entity, globalLightingRGBA.r, globalLightingRGBA.g, globalLightingRGBA.b, globalLightingRGBA.a);
    setEntityAnimation(entity, animation);

}

static void showHeld(u16 heldEntity, u16 carrier, u8 count) {

    if (count == 0) {
        deactivateEntity(heldEntity);
        return;
    }

    if (!(entities[heldEntity].flags & ENTITY_INITIALIZED)) {
        putSprite(heldEntity, SNOWBALL_ANIMATION_HELD + count - 1);
        // over the head, where it can be seen from every side
        setEntityAttachmentOffset(heldEntity, 0, carrier == ENTITY_PLAYER ? 68 : 56, 0);
        setEntityTrackingTarget(heldEntity, carrier, 0xFF);
    } else {
        setEntityAnimation(heldEntity, SNOWBALL_ANIMATION_HELD + count - 1);
    }

}

static void loadScoreSprite(u16 sprite, u8 *texture1, u8 *texture2, u16 *palette, AnimationFrameMetadata *metadata, u32 *spriteToPalette, u32 *spritesheet, f32 x, f32 y) {

    dmaSprite(sprite, (u32)&_snowballTextureSegmentRomStart, (u32)&_snowballTextureSegmentRomEnd,
        (u32)&_snowballAssetsIndexSegmentRomStart, (u32)&_snowballAssetsIndexSegmentRomEnd,
        (u32)&_snowballSpritesheetIndexSegmentRomStart, (u32)&_snowballSpritesheetIndexSegmentRomEnd,
        texture1, texture2, palette, metadata, (u8*)spriteToPalette, spritesheet, 1, FALSE);

    setSpriteViewSpacePosition(sprite, x, y, 256.0f);
    setSpriteScale(sprite, 1.0f, 1.0f, 1.0f);
    setBilinearFiltering(sprite, FALSE);
    setSpriteColor(sprite, 255, 255, 255, 255);
    setSpriteBlendMode(sprite, SPRITE_BLEND_ALPHA_MODULATED);

}

#define SCORE_BUFFERS(slot) (u8*)ENTITY_SLOT_##slot##_TEXTURE_1, (u8*)ENTITY_SLOT_##slot##_TEXTURE_2, (u16*)ENTITY_SLOT_##slot##_PALETTE, (AnimationFrameMetadata*)ENTITY_SLOT_##slot##_ANIM_METADATA, (u32*)ENTITY_SLOT_##slot##_TEXTURE_TO_PALETTE_LOOKUP, (u32*)ENTITY_SLOT_##slot##_SPRITESHEET_INDEX

// into the memory of villagers who aren't there
static void loadScore(void) {

    u8 i;

    loadScoreSprite(SCORE_YOU_SPRITE, SCORE_BUFFERS(34), -112.0f, 86.0f);
    loadScoreSprite(SCORE_BOYS_SPRITE, SCORE_BUFFERS(35), 112.0f, 86.0f);
    loadScoreSprite(TENS_SPRITE, SCORE_BUFFERS(36), -7.0f, 88.0f);
    loadScoreSprite(ONES_SPRITE, SCORE_BUFFERS(37), 7.0f, 88.0f);

    for (i = 0; i < 4; i++) {
        shownPictures[i] = 0xFF;
    }

}

static void showPicture(u16 sprite, u8 animation) {

    u8 *shown = &shownPictures[sprite - SCORE_YOU_SPRITE];

    if (*shown != animation) {
        resetAnimationState(sprite);
        startSpriteAnimation(sprite, animation, 0);
        *shown = animation;
    }

}

static void showScore(void) {

    u16 seconds = (roundFrames + FRAMES_PER_SECOND - 1) / FRAMES_PER_SECOND;
    u16 digits = seconds > 5 ? SNOWBALL_ANIMATION_DIGITS : SNOWBALL_ANIMATION_LAST_DIGITS;

    showPicture(SCORE_YOU_SPRITE, SNOWBALL_ANIMATION_SCORE_YOU + hits[0]);
    showPicture(SCORE_BOYS_SPRITE, SNOWBALL_ANIMATION_SCORE_BOYS + hits[1]);
    showPicture(TENS_SPRITE, digits + seconds / 10);
    showPicture(ONES_SPRITE, digits + seconds % 10);

}

static void resetFighter(Fighter *f, u16 entity, const f32 *place, u8 direction) {

    f->state = STANDING;
    f->timer = 0;
    f->protection = 0;
    f->balls = 0;
    f->stuck = 0;
    f->toPile = FALSE;
    f->direction = direction;
    f->velocityX = 0.0f;
    f->velocityZ = 0.0f;
    f->lastX = place[0];
    f->lastZ = place[1];

    setEntityCoordinates(entity, place[0], getTerrainHeightAtPosition(MAIN_MAP_INDEX, place[0], place[1]), place[1]);
    face(entity, direction);
    setEntityDirectionalAnimation(entity, 0);

}

static void setUpRound(void) {

    u8 i;

    for (i = 0; i < BOYS; i++) {

        if (!(entities[boyKinds[i].entity].flags & ENTITY_INITIALIZED)) {
            loadEntity(boyKinds[i].entity, boyKinds[i].asset, TRUE);
            setEntityCollidable(boyKinds[i].entity, TRUE);
            setEntityTracksCollisions(boyKinds[i].entity, TRUE);
            setEntityYMovement(boyKinds[i].entity, TRUE);
            setCameraTrackingEntity(boyKinds[i].entity, FALSE);
            setEntityColor(boyKinds[i].entity, globalLightingRGBA.r, globalLightingRGBA.g, globalLightingRGBA.b, globalLightingRGBA.a);
        }

        showHeld(boyKinds[i].heldEntity, boyKinds[i].entity, 0);
        resetFighter(&boys[i], boyKinds[i].entity, startPlaces[1 + i], 0);
        boys[i].balls = SNOWBALLS_PER_SCOOP;
        boys[i].pause = boyKinds[i].pauseMost;

    }

    for (i = 0; i < PILES; i++) {
        if (!(entities[FIRST_PILE_ENTITY + i].flags & ENTITY_INITIALIZED)) {
            putSprite(FIRST_PILE_ENTITY + i, SNOWBALL_ANIMATION_PILE);
            setEntityYMovement(FIRST_PILE_ENTITY + i, TRUE);
            setEntityCoordinates(FIRST_PILE_ENTITY + i, pilePlaces[i][0], 0.0f, pilePlaces[i][1]);
        }
    }

    for (i = 0; i < BALLS; i++) {
        balls[i].state = 0;
        deactivateEntity(FIRST_BALL_ENTITY + i);
    }

    showHeld(PLAYER_HELD_ENTITY, ENTITY_PLAYER, 0);
    resetFighter(&you, ENTITY_PLAYER, startPlaces[0], 4);

    hits[0] = 0;
    hits[1] = 0;
    roundFrames = ROUND_SECONDS * FRAMES_PER_SECOND;

    loadScore();
    showScore();

}

/* ---- the snowballs ------------------------------------------------------ */

static void splat(Ball *b, u8 entity) {
    b->state = 14;
    setEntityAnimation(entity, SNOWBALL_ANIMATION_SPLAT);
}

static void throwBall(u8 owner, u16 entity, f32 targetX, f32 targetZ) {

    Vec3f *from = &entities[entity].coordinates;
    f32 dx = targetX - from->x;
    f32 dz = targetZ - from->z;
    f32 distance = getLength(dx, dz);
    f32 steps;
    u8 i;

    if (distance < 1.0f) {
        return;
    }

    // it comes down before it gets there
    if (distance > BALL_REACH) {
        dx *= BALL_REACH / distance;
        dz *= BALL_REACH / distance;
        distance = BALL_REACH;
    }

    steps = distance / (owner == SNOWBALL_PLAYER ? YOUR_BALL_SPEED : THEIR_BALL_SPEED);

    if (steps < 4.0f) {
        steps = 4.0f;
    }

    for (i = 0; i < BALLS; i++) {

        if (balls[i].state == 0) {

            balls[i].state = 1;
            balls[i].owner = owner;
            balls[i].x = from->x;
            balls[i].y = from->y + BALL_HEIGHT;
            balls[i].z = from->z;
            balls[i].velocityX = dx / steps;
            balls[i].velocityZ = dz / steps;
            balls[i].velocityY = (BALL_BODY - BALL_HEIGHT) / steps + BALL_GRAVITY * steps / 2.0f;

            putSprite(FIRST_BALL_ENTITY + i, SNOWBALL_ANIMATION_FLYING);
            // its height is its own
            setEntityYMovement(FIRST_BALL_ENTITY + i, FALSE);
            setEntityCoordinates(FIRST_BALL_ENTITY + i, balls[i].x, balls[i].y, balls[i].z);

            playSfx(38 /* original throw SFX index */);

            return;

        }

    }

}

static bool isHitting(Ball *b, u16 entity) {

    Vec3f *at = &entities[entity].coordinates;

    return square(b->x - at->x) + square(b->z - at->z) < square(b->owner == SNOWBALL_PLAYER ? YOUR_BALL_RADIUS : THEIR_BALL_RADIUS) && at->y - 4.0f < b->y && b->y < at->y + BALL_TALL;

}

static void knockDown(Fighter *f, u16 entity, u16 heldEntity) {

    f->state = ON_THE_GROUND;
    f->timer = HIT_STEPS;
    f->protection = HIT_STEPS + PROTECTED_STEPS;
    f->balls = 0;
    f->toPile = FALSE;
    showHeld(heldEntity, entity, 0);

    playSfx(FISHING_ROD_CAST);

}

static void updateBalls(void) {

    Ball *b;
    f32 ground;
    u8 i, j;

    for (i = 0; i < BALLS; i++) {

        b = &balls[i];

        if (b->state == 0) {
            continue;
        }

        if (b->state > 1) {
            if (--b->state == 1) {
                b->state = 0;
                deactivateEntity(FIRST_BALL_ENTITY + i);
            }
            continue;
        }

        b->x += b->velocityX;
        b->y += b->velocityY;
        b->z += b->velocityZ;
        b->velocityY -= BALL_GRAVITY;

        ground = getTerrainHeightAtPosition(MAIN_MAP_INDEX, b->x, b->z);

        setEntityCoordinates(FIRST_BALL_ENTITY + i, b->x, b->y, b->z);

        if (b->owner == SNOWBALL_PLAYER) {

            for (j = 0; j < BOYS && b->state == 1; j++) {
                if (boys[j].protection == 0 && isHitting(b, boyKinds[j].entity)) {
                    knockDown(&boys[j], boyKinds[j].entity, boyKinds[j].heldEntity);
                    hits[0]++;
                    splat(b, FIRST_BALL_ENTITY + i);
                }
            }

        } else if (you.protection == 0 && isHitting(b, ENTITY_PLAYER)) {
            knockDown(&you, ENTITY_PLAYER, PLAYER_HELD_ENTITY);
            hits[1]++;
            splat(b, FIRST_BALL_ENTITY + i);
        }

        // the ground, or a wall
        if (b->state == 1 && b->y <= ground + 2.0f) {
            splat(b, FIRST_BALL_ENTITY + i);
        }

        // nobody is hit twice in one step, or the round over twice
        if (hits[0] >= HITS_TO_WIN || hits[1] >= HITS_TO_WIN) {
            return;
        }

    }

}

static void updateFighter(Fighter *f, u16 entity) {

    Vec3f *at = &entities[entity].coordinates;
    u8 shade = 255;

    f->velocityX = at->x - f->lastX;
    f->velocityZ = at->z - f->lastZ;
    f->lastX = at->x;
    f->lastZ = at->z;

    if (f->protection) {
        f->protection--;
        shade = f->protection % 6 < 3 ? 255 : 160;
    }

    setEntityColor(entity, globalLightingRGBA.r * shade / 255, globalLightingRGBA.g * shade / 255, globalLightingRGBA.b, globalLightingRGBA.a);

}

static bool isAtPile(f32 x, f32 z, u8 *direction) {

    u8 i;

    for (i = 0; i < PILES; i++) {
        if (square(pilePlaces[i][0] - x) + square(pilePlaces[i][1] - z) < square(SCOOP_REACH)) {
            *direction = getDirection(pilePlaces[i][0] - x, pilePlaces[i][1] - z);
            return TRUE;
        }
    }

    return FALSE;

}

static void throwAsPlayer(void) {

    Vec3f *from = &entities[ENTITY_PLAYER].coordinates;
    Vec3f facing = getMovementVectorFromDirection(1.0f, you.direction, 0.0f);
    f32 length = getLength(facing.x, facing.z);
    f32 best = AIM_CONE;
    f32 targetX, targetZ, dx, dz, distance, dot, ahead;
    u8 i;

    facing.x /= length;
    facing.z /= length;

    targetX = from->x + facing.x * 180.0f;
    targetZ = from->z + facing.z * 180.0f;

    for (i = 0; i < BOYS; i++) {

        dx = entities[boyKinds[i].entity].coordinates.x - from->x;
        dz = entities[boyKinds[i].entity].coordinates.z - from->z;
        distance = getLength(dx, dz);

        if (distance < 1.0f || distance > BALL_REACH) {
            continue;
        }

        dot = (dx * facing.x + dz * facing.z) / distance;

        if (dot > best) {
            best = dot;
            ahead = AIM_AHEAD * distance / YOUR_BALL_SPEED;
            targetX = from->x + dx + boys[i].velocityX * ahead;
            targetZ = from->z + dz + boys[i].velocityZ * ahead;
        }

    }

    throwBall(SNOWBALL_PLAYER, ENTITY_PLAYER, targetX, targetZ);

}

static void movePlayer(void) {

    u8 direction = getAnalogStickDirection(CONTROLLER_1);
    f32 speed = getAnalogStickMagnitude(CONTROLLER_1);
    u16 animation = you.balls ? PLAYER_ANIMATION_24 : PLAYER_ANIMATION_0;
    Vec3f vec;
    Vec3f *at = &entities[ENTITY_PLAYER].coordinates;

    if (direction == 0xFF) {
        setEntityDirectionalAnimation(ENTITY_PLAYER, animation);
        return;
    }

    direction = convertScreenDirectionToWorldDirection(direction, MAIN_MAP_INDEX);
    you.direction = direction;
    face(ENTITY_PLAYER, direction);

    // the animations come in this order: standing, walking, running
    setEntityDirectionalAnimation(ENTITY_PLAYER, animation + (speed >= 4.0f ? 16 : 8));

    if (speed >= 4.0f && checkEntityShouldPlaySoundEffect(ENTITY_PLAYER)) {
        playSfx(WALKING_SFX);
    }

    speed = (s8)speed;
    vec = getMovementVectorFromDirection(speed, direction, 0.0f);

    // along the edge of the field
    if ((vec.x < 0.0f && at->x + vec.x < FIELD_LEFT) || (vec.x > 0.0f && at->x + vec.x > FIELD_RIGHT)) {
        vec.x = 0.0f;
    }

    if ((vec.z < 0.0f && at->z + vec.z < FIELD_TOP) || (vec.z > 0.0f && at->z + vec.z > FIELD_BOTTOM)) {
        vec.z = 0.0f;
    }

    setEntityMovementVector(ENTITY_PLAYER, vec.x, vec.y, vec.z, speed);

}

static void updateYou(void) {

    u8 direction;
    bool scoop;

    updateFighter(&you, ENTITY_PLAYER);
    playerIdleCounter = 0;

    switch (you.state) {

        case ON_THE_GROUND:
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_508);
            if (--you.timer == 0) {
                you.state = STANDING;
            }
            return;

        case SCOOPING:
            if (--you.timer == 0) {
                you.state = STANDING;
                you.balls = SNOWBALLS_PER_SCOOP;
                showHeld(PLAYER_HELD_ENTITY, ENTITY_PLAYER, you.balls);
            }
            return;

        case THROWING:
            if (--you.timer == THROW_STEPS - THROW_RELEASE) {
                throwAsPlayer();
                you.balls--;
                showHeld(PLAYER_HELD_ENTITY, ENTITY_PLAYER, you.balls);
            }
            if (you.timer == 0) {
                you.state = STANDING;
            }
            return;

    }

    if (checkButtonPressed(CONTROLLER_1, BUTTON_A) || checkButtonPressed(CONTROLLER_1, BUTTON_B)) {

        // A throws as long as there is something to throw, B fills up first
        scoop = checkButtonPressed(CONTROLLER_1, BUTTON_A) ? you.balls == 0 : you.balls < SNOWBALLS_PER_SCOOP;

        if (scoop && isAtPile(entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z, &direction)) {
            you.state = SCOOPING;
            you.timer = SCOOP_STEPS;
            you.direction = direction;
            face(ENTITY_PLAYER, direction);
            showHeld(PLAYER_HELD_ENTITY, ENTITY_PLAYER, 0);
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_429);
            playSfx(PICKING_UP_SFX);
            return;
        }

        if (you.balls) {
            you.state = THROWING;
            you.timer = THROW_STEPS;
            setEntityDirectionalAnimation(ENTITY_PLAYER, PLAYER_ANIMATION_421);
            return;
        }

    }

    movePlayer();

}

// nothing taller than they are between them
static bool canSeePlayer(u16 entity) {

    Vec3f *from = &entities[entity].coordinates;
    Vec3f *to = &entities[ENTITY_PLAYER].coordinates;
    u8 i;

    for (i = 1; i < 6; i++) {
        if (getTerrainHeightAtPosition(MAIN_MAP_INDEX, from->x + (to->x - from->x) * i / 6.0f, from->z + (to->z - from->z) * i / 6.0f) > from->y + 24.0f) {
            return FALSE;
        }
    }

    return TRUE;

}

static void chooseWay(Fighter *f, const BoyKind *kind) {

    Vec3f *at = &entities[kind->entity].coordinates;
    Vec3f *to = &entities[ENTITY_PLAYER].coordinates;
    Vec3f vec;
    f32 distance;
    f32 best = 10000000.0f;
    u8 i;

    f->stuck = 0;
    f->state = RUNNING;
    f->toPile = FALSE;

    if (f->balls == 0) {

        for (i = 0; i < PILES; i++) {
            distance = square(pilePlaces[i][0] - at->x) + square(pilePlaces[i][1] - at->z);
            if (distance < best) {
                best = distance;
                f->targetX = pilePlaces[i][0];
                f->targetZ = pilePlaces[i][1];
            }
        }

        f->toPile = TRUE;
        return;

    }

    // somewhere around the player, not too near
    for (i = 0; i < 8; i++) {

        vec = getMovementVectorFromDirection(8.0f, getRandomNumberInRange(0, 7), 0.0f);
        distance = getRandom(kind->near, kind->far) / getLength(vec.x, vec.z);
        f->targetX = to->x + vec.x * distance;
        f->targetZ = to->z + vec.z * distance;

        if (isInField(f->targetX, f->targetZ)) {
            return;
        }

    }

    f->targetX = getRandom(FIELD_LEFT, FIELD_RIGHT);
    f->targetZ = getRandom(FIELD_TOP, FIELD_BOTTOM);

}

static void run(Fighter *f, const BoyKind *kind) {

    Vec3f *at = &entities[kind->entity].coordinates;
    f32 dx = f->targetX - at->x;
    f32 dz = f->targetZ - at->z;
    f32 distance = getLength(dx, dz);
    f32 speed = kind->speed;
    u8 direction;

    if (f->toPile && distance < SCOOP_REACH - 6.0f) {
        f->state = SCOOPING;
        f->timer = SCOOP_STEPS * 2;
        face(kind->entity, getDirection(dx, dz));
        setEntityDirectionalAnimation(kind->entity, 0);
        return;
    }

    if (distance < 8.0f) {
        chooseWay(f, kind);
        return;
    }

    // something is in the way: somewhere else, or around it on the way to a pile
    if (getLength(f->velocityX, f->velocityZ) < speed * 0.3f) {
        if (++f->stuck > 5) {
            f->toPile = FALSE;
            f->stuck = 0;
            f->targetX = at->x + getRandom(-80.0f, 80.0f);
            f->targetZ = at->z + getRandom(-80.0f, 80.0f);
            return;
        }
    } else {
        f->stuck = 0;
    }

    // straight there, and not in one of the eight directions
    direction = getDirection(dx, dz);
    face(kind->entity, direction);
    setEntityDirectionalAnimation(kind->entity, kind->running);

    dx *= speed / distance;
    dz *= speed / distance;
    setEntityMovementVector(kind->entity, dx, 0.0f, dz, speed);

}

static void throwAsBoy(Fighter *f, const BoyKind *kind) {

    Vec3f *from = &entities[kind->entity].coordinates;
    f32 targetX = entities[ENTITY_PLAYER].coordinates.x;
    f32 targetZ = entities[ENTITY_PLAYER].coordinates.z;
    f32 ahead = getLength(targetX - from->x, targetZ - from->z) / THEIR_BALL_SPEED;

    if (getRandomNumberInRange(0, 99) < kind->aheadChance) {
        targetX += you.velocityX * ahead;
        targetZ += you.velocityZ * ahead;
    }

    targetX += getRandom(-(f32)kind->scatter, kind->scatter);
    targetZ += getRandom(-(f32)kind->scatter, kind->scatter);

    throwBall(SNOWBALL_BOYS, kind->entity, targetX, targetZ);

}

static void updateBoy(Fighter *f, const BoyKind *kind) {

    Vec3f *at = &entities[kind->entity].coordinates;
    Vec3f *to = &entities[ENTITY_PLAYER].coordinates;
    u8 screen;

    updateFighter(f, kind->entity);

    if (f->pause) {
        f->pause--;
    }

    switch (f->state) {

        case ON_THE_GROUND:
            // no picture of a fall: a jump back in fright
            setEntityDirectionalAnimation(kind->entity, kind->aiming);
            if (--f->timer == 0) {
                f->pause = kind->pauseLeast;
                chooseWay(f, kind);
            }
            break;

        case SCOOPING:
            if (--f->timer == 0) {
                f->balls = SNOWBALLS_PER_SCOOP;
                chooseWay(f, kind);
            }
            break;

        case LAUGHING:
            if (--f->timer == 0) {
                chooseWay(f, kind);
            }
            break;

        case AIMING:
            face(kind->entity, getDirection(to->x - at->x, to->z - at->z));
            setEntityDirectionalAnimation(kind->entity, kind->aiming);
            if (--f->timer == 0) {
                f->state = THROWING;
                f->timer = 8;
                f->balls--;
                showHeld(kind->heldEntity, kind->entity, 0);
                setEntityDirectionalAnimation(kind->entity, kind->throwing);
                throwAsBoy(f, kind);
            }
            break;

        case THROWING:
            if (--f->timer == 0) {
                f->pause = getRandomNumberInRange(kind->pauseLeast, kind->pauseMost);
                chooseWay(f, kind);
                if (getRandomNumberInRange(0, 99) < kind->laughChance) {
                    f->state = LAUGHING;
                    f->timer = 44;
                    // towards the screen, to the left or to the right
                    screen = entities[kind->entity].direction;
                    setEntityAnimation(kind->entity, kind->laughing + (0 < screen && screen < 4 ? 0 : 3));
                }
            }
            break;

        default:
            if (f->state == STANDING) {
                chooseWay(f, kind);
            }
            if (f->pause == 0 && f->balls && square(to->x - at->x) + square(to->z - at->z) < square(BALL_REACH - 40.0f) && canSeePlayer(kind->entity)) {
                f->state = AIMING;
                f->timer = kind->aimSteps;
                showHeld(kind->heldEntity, kind->entity, 1);
                break;
            }
            run(f, kind);
            break;

    }

}

#define NO_MESSAGE_BOXES 0
#define FIRST_MESSAGE_BOX 1
#define ALL_MESSAGE_BOXES 0xFF

static void showMessageBoxes(u8 shown) {

    u8 i;

    for (i = 0; i < MAX_MESSAGE_BOXES; i++) {
        if (shown & (1 << i)) {
            if (hiddenMessageBoxes & (1 << i)) {
                messageBoxes[i].flags |= MESSAGE_BOX_ACTIVE;
                hiddenMessageBoxes &= ~(1 << i);
            }
        } else if (messageBoxes[i].flags & MESSAGE_BOX_ACTIVE) {
            messageBoxes[i].flags &= ~MESSAGE_BOX_ACTIVE;
            hiddenMessageBoxes |= 1 << i;
        }
    }

}

static void countDown(void) {

    u32 frames = nuScRetraceCounter - lastFrame;

    lastFrame = nuScRetraceCounter;
    roundFrames = frames < roundFrames ? roundFrames - frames : 0;

}

static void finishGame(void) {

    u8 i;

    if (roundsWon[0] == roundsWon[1]) {
        gSnowballWinner = SNOWBALL_EVEN;
    } else {
        gSnowballWinner = roundsWon[0] > roundsWon[1] ? SNOWBALL_PLAYER : SNOWBALL_BOYS;
    }

    setLifeEventBit(SNOWBALL_FIGHT_OVER);

    npcAffection[KENT] += adjustValue(npcAffection[KENT], 10, MAX_AFFECTION);
    npcAffection[STU] += adjustValue(npcAffection[STU], 10, MAX_AFFECTION);
    gHappiness += adjustValue(gHappiness, 5, MAX_HAPPINESS);

    if (gSnowballWinner == SNOWBALL_PLAYER) {
        gSnowballPrize = 2;
        // addItemToRucksack also takes the slot after the last one, which is the player's hands
        for (i = 0; i < sizeof(gPlayer.belongingsSlots) && gSnowballPrize == 2; i++) {
            if (gPlayer.belongingsSlots[i] == 0) {
                gPlayer.belongingsSlots[i] = COOKIES_HELD_ITEM;
                gSnowballPrize = 1;
            }
        }
    }

}

static void finishRound(void) {

    u8 i;

    if (hits[0] == hits[1]) {
        gSnowballRoundWinner = SNOWBALL_NOBODY;
    } else if (hits[0] > hits[1]) {
        gSnowballRoundWinner = SNOWBALL_PLAYER;
        roundsWon[0]++;
    } else {
        gSnowballRoundWinner = SNOWBALL_BOYS;
        roundsWon[1]++;
    }

    if (roundsWon[0] == ROUNDS_TO_WIN || roundsWon[1] == ROUNDS_TO_WIN || gSnowballRound == ROUNDS) {
        finishGame();
    }

    // whoever is on the ground stays there
    for (i = 0; i < BOYS; i++) {
        if (boys[i].state != ON_THE_GROUND) {
            setEntityDirectionalAnimation(boyKinds[i].entity, 0);
        }
        showHeld(boyKinds[i].heldEntity, boyKinds[i].entity, 0);
    }

    if (you.state != ON_THE_GROUND) {
        setEntityDirectionalAnimation(ENTITY_PLAYER, you.balls ? PLAYER_ANIMATION_24 : PLAYER_ANIMATION_0);
    }

    playSfx(WHISTLE);
    showMessageBoxes(FIRST_MESSAGE_BOX);

    gSnowballState = SNOWBALL_ROUND_OVER;

}

// every step of the main loop. TRUE: the player isn't the game's to move now, and the clock stands still
bool updateSnowballFight(void) {

    u8 i;

    if (gSnowballState == SNOWBALL_OFF) {
        return FALSE;
    }

    if (gBaseMapIndex != VILLAGE_1) {
        showMessageBoxes(ALL_MESSAGE_BOXES);
        gSnowballState = SNOWBALL_OFF;
        return FALSE;
    }

    switch (gSnowballState) {

        case SNOWBALL_NEW_GAME:
            gSnowballRound = 0;
            gSnowballWinner = SNOWBALL_NOBODY;
            gSnowballPrize = 0;
            roundsWon[0] = 0;
            roundsWon[1] = 0;

        case SNOWBALL_NEW_ROUND:
            gSnowballRound++;
            setUpRound();
            gSnowballState = SNOWBALL_READY;
            break;

        case SNOWBALL_PLAYING:

            // the first step
            if (roundFrames == ROUND_SECONDS * FRAMES_PER_SECOND) {
                lastFrame = nuScRetraceCounter - 1;
                showMessageBoxes(NO_MESSAGE_BOXES);
            }

            updateYou();

            for (i = 0; i < BOYS; i++) {
                updateBoy(&boys[i], &boyKinds[i]);
            }

            updateBalls();
            countDown();
            showScore();

            if (hits[0] >= HITS_TO_WIN || hits[1] >= HITS_TO_WIN || roundFrames == 0) {
                finishRound();
            }

            break;

        case SNOWBALL_ROUND_OVER:
            // what is in the air comes down, and hits nobody any more
            for (i = 0; i < BALLS; i++) {
                if (balls[i].state == 1) {
                    splat(&balls[i], FIRST_BALL_ENTITY + i);
                }
            }
            updateBalls();
            break;

    }

    return TRUE;

}

// the player comes out of the house
bool startSnowballInvitation(void) {

    if (!SNOWBALL_DAY || gHour < SNOWBALL_FIRST_HOUR || SNOWBALL_LAST_HOUR <= gHour) {
        return FALSE;
    }

    if (previousMapIndex != HOUSE || checkLifeEventBit(SNOWBALL_FIGHT_OVER)) {
        return FALSE;
    }

    gCutsceneIndex = CUTSCENE_SNOWBALL_INVITATION;
    loadCutscene(FALSE);

    return TRUE;

}

// after "Let's go!"
void startSnowballFight(void) {

    deactivateSprites();
    deactivateGlobalSprites();
    initializeCutsceneExecutors();
    deactivateNPCEntities();
    deactivateAnimalEntities();
    clearAllItemContextSlots();
    initializeEntityInstances(1);

    gSnowballState = SNOWBALL_ARRIVING;

    setSpawnPoint(VILLAGE_1_SPAWN_POINT_10);
    gCutsceneIndex = CUTSCENE_SNOWBALL_FIGHT;
    loadCutscene(FALSE);
    loadMapAtSpawnPoint(VILLAGE_1_SPAWN_POINT_10);

}

void endSnowballFight(void) {

    showMessageBoxes(ALL_MESSAGE_BOXES);
    gSnowballState = SNOWBALL_OFF;
    setPlayerAction(CONTROLLER_INPUT, ANIM_DEFAULT);
    setSpawnPoint(VILLAGE_1_SPAWN_POINT_10);
    setMainLoopCallbackFunctionIndex(MAP_LOAD);

}

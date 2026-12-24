#include "common.h"

#include "game/skating.h"

#include "system/controller.h"
#include "system/cutscene.h"
#include "system/entity.h"
#include "system/globalSprites.h"
#include "system/graphic.h"
#include "system/map.h"
#include "system/mapController.h"
#include "system/math.h"

#include "game/cutscenes.h"
#include "game/game.h"
#include "game/gameAudio.h"
#include "game/gameStatus.h"
#include "game/items.h"
#include "game/level.h"
#include "game/npc.h"
#include "game/player.h"
#include "game/time.h"
#include "game/weather.h"

#include "mainLoop.h"

#include "assetIndices/entities.h"
#include "assetIndices/maps.h"
#include "assetIndices/sfxs.h"
#include "data/animation/entityAnimationScripts/animationLabels/player.h"

extern CutsceneExecutor cutsceneExecutors[];

#define SKATE_SPEED 6.5f
#define SKATE_GRIP 0.07f
#define SKATE_GLIDE 0.94f
#define SKATE_STOP_SPEED 0.35f
#define SKATE_RAILING_BOUNCE 0.2f
#define SKATE_SKATER_BOUNCE 0.6f
#define SKATE_SKATER_PUSH 2.0f
#define SKATE_RADIUS 16.0f

#define RINK_MIDDLE_X -16.0f
#define RINK_MIDDLE_Z -16.0f
#define RINK_OPEN_X 112.0f
#define RINK_OPEN_Z 176.0f
#define RINK_OPEN_DIAGONAL 235.0f

#define RINK_OPENING_X 130.0f

#define SKATE_SFX BRUSH_SFX
#define SKATE_SFX_VOLUME 70
#define SKATE_SFX_PUSH 2.0f
#define SKATE_SFX_STEPS 36

#define SKATER_GAP 44.0f
#define SKATER_HALF_WIDTH 25.0f
#define SKATER_PATIENCE 75

#define TALK_DISTANCE 48.0f

static const u8 poseFrames[8] = { 1, 5, 1, 1, 1, 1, 1, 5 };

#define MAX_SKATERS 4
#define FIRST_SKATER_ENTITY 31
#define FIRST_SKATER_EXECUTOR 1

#define RAILING_PROBES 16

u8 gSkatingMode;
u8 gPlayerOnIce;
u8 gSkaterTalkedTo;
u32 gRinkGuests;

typedef struct {
    f32 x;
    f32 z;
    f32 velocityX;
    f32 velocityZ;
    u16 waited;
    bool known;
} Skater;

static Skater skaters[MAX_SKATERS];

static bool isSkating;
static f32 velocityX;
static f32 velocityZ;
static f32 lastX;
static f32 lastZ;
static bool triedToMove;
static u16 strokeTimer;

static const f32 circleX[RAILING_PROBES] = { 0.0f, -0.383f, -0.707f, -0.924f, -1.0f, -0.924f, -0.707f, -0.383f, 0.0f, 0.383f, 0.707f, 0.924f, 1.0f, 0.924f, 0.707f, 0.383f };
static const f32 circleZ[RAILING_PROBES] = { 1.0f, 0.924f, 0.707f, 0.383f, 0.0f, -0.383f, -0.707f, -0.924f, -1.0f, -0.924f, -0.707f, -0.383f, 0.0f, 0.383f, 0.707f, 0.924f };

static f32 getLength(f32 x, f32 z) {
    return sqrtf(x * x + z * z);
}

void setupIceRink(void) {

    u8 i;

    gSkatingMode = FALSE;
    gPlayerOnIce = FALSE;
    gSkaterTalkedTo = 0;
    gRinkGuests = 0;

    for (i = 0; i < MAX_SKATERS; i++) {
        skaters[i].known = FALSE;
        skaters[i].waited = 0;
    }

    if (7 < gHour && gHour < 21) {
        gRinkGuests |= 1 << RINK_GUEST_VISITORS;
    }

    if (gDayOfWeek == SATURDAY && gWeather == SUNNY && 8 < gHour && gHour < 15) {
        gRinkGuests |= 1 << RINK_GUEST_KENT_AND_STU;
    }

}

static void faceVelocity(u16 entityIndex, f32 x, f32 z) {

    u8 current = convertScreenDirectionToWorldDirection(entities[entityIndex].direction, MAIN_MAP_INDEX);
    u8 best = current;
    f32 bestDot = x * circleX[current * 2] + z * circleZ[current * 2] + 0.06f * getLength(x, z);
    f32 dot;
    u8 i;

    for (i = 0; i < 8; i++) {
        dot = x * circleX[i * 2] + z * circleZ[i * 2];
        if (dot > bestDot) {
            bestDot = dot;
            best = i;
        }
    }

    setEntityDirection(entityIndex, convertWorldDirectionToScreenDirection(best, MAIN_MAP_INDEX));

}

static u16 countFrames(u16 spriteIndex, u16 animation) {

    u32 *offsets = globalSprites[spriteIndex].animationIndexPtr;
    u8 *data;

    if (offsets[animation] == offsets[animation + 1]) {
        return 0;
    }

    data = (u8*)offsets + offsets[animation];

    return data[4] | data[5] << 8;

}

static void holdPose(u16 entityIndex, u16 animation) {

    Entity *ent = &entities[entityIndex];
    u16 index = animation + ent->direction;
    u16 script;
    u16 frames;

    setEntityDirectionalAnimation(entityIndex, animation);

    if (ent->animationIndices.nextAnimationIndex != index || (globalSprites[ent->globalSpriteIndex].stateFlags & SPRITE_ANIMATION_PLAYING)) {

        script = entityAssetDescriptors[ent->entityAssetIndex].animationScripts[index];
        frames = countFrames(ent->globalSpriteIndex, script & 0x1FFF);

        // no picture of a step in this direction: stand. The first eight animations are everybody's standing ones
        if (frames == 0) {
            script = entityAssetDescriptors[ent->entityAssetIndex].animationScripts[ent->direction];
        }

        resetAnimationState(ent->globalSpriteIndex);
        startSpriteAnimation(ent->globalSpriteIndex, script & 0x1FFF, poseFrames[ent->direction] < frames ? poseFrames[ent->direction] : 0);
        setSpriteFlip(ent->globalSpriteIndex, (script & 0x8000) != 0, FALSE);

        ent->animationIndices.nextAnimationIndex = index;

    }

}

// far enough from the railing to do without looking for it
static bool isInMiddle(f32 x, f32 z) {

    x -= RINK_MIDDLE_X;
    z -= RINK_MIDDLE_Z;

    if (x < 0.0f) {
        x = -x;
    }

    if (z < 0.0f) {
        z = -z;
    }

    return x < RINK_OPEN_X && z < RINK_OPEN_Z && x + z < RINK_OPEN_DIAGONAL;

}

static bool findRailing(f32 x, f32 z, f32 *towardsX, f32 *towardsZ) {

    f32 y = entities[ENTITY_PLAYER].coordinates.y;
    f32 height;
    f32 length;
    bool found = FALSE;
    u8 i;

    *towardsX = 0.0f;
    *towardsZ = 0.0f;

    for (i = 0; i < RAILING_PROBES; i++) {

        if (velocityX * circleX[i] + velocityZ * circleZ[i] <= 0.0f) {
            continue;
        }

        height = getTerrainHeightAtPosition(MAIN_MAP_INDEX, x + circleX[i] * SKATE_RADIUS, z + circleZ[i] * SKATE_RADIUS);

        // the same limits as checkTerrainMovementCollision()
        if (y + 24.0f <= height || height <= y - 24.0f) {
            *towardsX += circleX[i];
            *towardsZ += circleZ[i];
            found = TRUE;
        }

    }

    if (found) {
        length = getLength(*towardsX, *towardsZ);
        *towardsX /= length;
        *towardsZ /= length;
    }

    return found;

}

// slide along the railing: take away the part of the velocity that goes into it
static void keepInsideRailing(void) {

    Entity *player = &entities[ENTITY_PLAYER];
    f32 towardsX;
    f32 towardsZ;
    f32 into;
    u8 i;

    for (i = 0; i < 3; i++) {

        if (velocityX == 0.0f && velocityZ == 0.0f) {
            return;
        }

        if (isInMiddle(player->coordinates.x + velocityX, player->coordinates.z + velocityZ)) {
            return;
        }

        if (!findRailing(player->coordinates.x + velocityX, player->coordinates.z + velocityZ, &towardsX, &towardsZ)) {
            return;
        }

        into = velocityX * towardsX + velocityZ * towardsZ;

        if (into > 0.0f) {
            into *= 1.0f + SKATE_RAILING_BOUNCE;
        } else {
            into = 0.0f;
        }

        // and a little away from it, or the next look finds it again
        into += 0.2f;

        velocityX -= towardsX * into;
        velocityZ -= towardsZ * into;

    }

    velocityX = 0.0f;
    velocityZ = 0.0f;

}

static void stopSkating(void) {

    isSkating = FALSE;
    velocityX = 0.0f;
    velocityZ = 0.0f;
    triedToMove = FALSE;

    enableEntityMovement(ENTITY_PLAYER, TRUE);

    // or a run in the same direction would stay the still frame
    entities[ENTITY_PLAYER].animationIndices.nextAnimationIndex = 0xFFFF;

}

static bool isInTheWay(Skater *skater, f32 x, f32 z) {

    f32 speed = getLength(skater->velocityX, skater->velocityZ);
    f32 ahead;
    f32 aside;

    if (speed == 0.0f) {
        return FALSE;
    }

    x -= skater->x;
    z -= skater->z;

    ahead = (x * skater->velocityX + z * skater->velocityZ) / speed;
    aside = (x * skater->velocityZ - z * skater->velocityX) / speed;

    return 0.0f < ahead && ahead < SKATER_GAP && -SKATER_HALF_WIDTH < aside && aside < SKATER_HALF_WIDTH;

}

static void updateSkaters(void) {

    CutsceneExecutor *exec;
    Entity *ent;
    Skater *skater;
    bool blocked;
    u8 i, j;

    for (i = 0; i < MAX_SKATERS; i++) {

        exec = &cutsceneExecutors[FIRST_SKATER_EXECUTOR + i];
        ent = &entities[FIRST_SKATER_ENTITY + i];
        skater = &skaters[i];

        if (!(gCutsceneFlags & CUTSCENE_ACTIVE) || !(exec->flags & CUTSCENE_ENTITY_ASSET)) {
            skater->known = FALSE;
            continue;
        }

        if (skater->known && (ent->coordinates.x != skater->x || ent->coordinates.z != skater->z)) {
            skater->velocityX = ent->coordinates.x - skater->x;
            skater->velocityZ = ent->coordinates.z - skater->z;
            faceVelocity(FIRST_SKATER_ENTITY + i, skater->velocityX, skater->velocityZ);
        } else if (!skater->known) {
            skater->velocityX = 0.0f;
            skater->velocityZ = 0.0f;
        }

        skater->x = ent->coordinates.x;
        skater->z = ent->coordinates.z;
        skater->known = TRUE;

        holdPose(FIRST_SKATER_ENTITY + i, exec->walkingAnimation);

        blocked = isInTheWay(skater, entities[ENTITY_PLAYER].coordinates.x, entities[ENTITY_PLAYER].coordinates.z);

        for (j = 0; j < MAX_SKATERS; j++) {
            if (j != i && skaters[j].known && isInTheWay(skater, skaters[j].x, skaters[j].z)) {
                blocked = TRUE;
            }
        }

        if (!blocked) {
            skater->waited = 0;
        }

        if (blocked && skater->waited < SKATER_PATIENCE) {
            skater->waited++;
            exec->flags |= CUTSCENE_PAUSE_EXECUTION;
        } else {
            exec->flags &= ~CUTSCENE_PAUSE_EXECUTION;
        }

    }

}

static void playStroke(f32 push) {

    if (strokeTimer) {
        strokeTimer--;
    } else if (push > SKATE_SFX_PUSH && SKATE_SFX != 0xFF) {
        playSfx(SKATE_SFX);
        setSfxVolume(SKATE_SFX + 1, SKATE_SFX_VOLUME);
        strokeTimer = SKATE_SFX_STEPS;
    }

}

static void steer(void) {

    u8 direction = getAnalogStickDirection(CONTROLLER_1);
    f32 speed;
    Vec3f wanted;

    if (direction == 0xFF) {

        velocityX *= SKATE_GLIDE;
        velocityZ *= SKATE_GLIDE;

        if (getLength(velocityX, velocityZ) < SKATE_STOP_SPEED) {
            velocityX = 0.0f;
            velocityZ = 0.0f;
        }

        playStroke(0.0f);

        return;

    }

    // 3 is the least the stick gives, 6 or 7 the most
    speed = getAnalogStickMagnitude(CONTROLLER_1) * SKATE_SPEED / 6.0f;

    if (speed > SKATE_SPEED) {
        speed = SKATE_SPEED;
    }

    wanted = getMovementVectorFromDirection(speed, convertScreenDirectionToWorldDirection(direction, MAIN_MAP_INDEX), 0.0f);

    playStroke(getLength(wanted.x - velocityX, wanted.z - velocityZ));

    velocityX += (wanted.x - velocityX) * SKATE_GRIP;
    velocityZ += (wanted.z - velocityZ) * SKATE_GRIP;

}

static void bounceOffSkater(void) {

    Entity *player = &entities[ENTITY_PLAYER];
    f32 nearest = 100.0f;
    f32 speed = getLength(velocityX, velocityZ) * SKATE_SKATER_BOUNCE;
    f32 x;
    f32 z;
    f32 distance;
    u8 i;

    if (speed < SKATE_SKATER_PUSH) {
        speed = SKATE_SKATER_PUSH;
    }

    velocityX = -velocityX;
    velocityZ = -velocityZ;

    for (i = 0; i < MAX_SKATERS; i++) {

        if (!skaters[i].known) {
            continue;
        }

        x = player->coordinates.x - skaters[i].x;
        z = player->coordinates.z - skaters[i].z;
        distance = getLength(x, z);

        if (0.0f < distance && distance < nearest) {
            nearest = distance;
            velocityX = x * speed / distance;
            velocityZ = z * speed / distance;
        }

    }

}

static u8 getSkaterInFront(void) {

    Entity *player = &entities[ENTITY_PLAYER];
    f32 nearest = TALK_DISTANCE;
    f32 x;
    f32 z;
    f32 distance;
    u8 direction = convertScreenDirectionToWorldDirection(player->direction, MAIN_MAP_INDEX);
    u8 found = 0;
    u8 i;

    for (i = 0; i < MAX_SKATERS; i++) {

        if (!skaters[i].known) {
            continue;
        }

        x = skaters[i].x - player->coordinates.x;
        z = skaters[i].z - player->coordinates.z;
        distance = getLength(x, z);

        // within 60 degrees of straight ahead
        if (distance < nearest && x * circleX[direction * 2] + z * circleZ[direction * 2] >= 0.5f * distance) {
            nearest = distance;
            found = i + 1;
        }

    }

    return found;

}

static bool handleSkatingButtons(void) {

    if (checkButtonPressed(CONTROLLER_1, BUTTON_A)) {

        // the cutscene stops everybody and shows what they say
        gSkaterTalkedTo = getSkaterInFront();

        if (gSkaterTalkedTo) {
            return TRUE;
        }

    }

    if (checkButtonPressed(CONTROLLER_1, BUTTON_START) && !checkDailyEventBit(BLOCK_PAUSE_SCREEN)) {
        pauseGameplay();
        loadOverlayScreen(1, PAUSE_SCREEN_LOAD);
        playSfx(MENU_OPEN_SFX);
        return TRUE;
    }

    return FALSE;

}

bool updateIceSkating(void) {

    Entity *player = &entities[ENTITY_PLAYER];
    Vec3f start;
    bool holding;
    bool bumped = FALSE;

    if (gBaseMapIndex != SQUARE || !ICE_RINK_DAY) {

        gPlayerOnIce = FALSE;
        gSkatingMode = FALSE;

        if (isSkating) {
            stopSkating();
        }

        return FALSE;

    }

    updateSkaters();

    gPlayerOnIce = player->coordinates.x < RINK_OPENING_X
        && getLevelInteractionIndexFromEntityPosition(ENTITY_PLAYER, 0.0f, 0.0f) == ICE_INTERACTION_INDEX;

    if (!gSkatingMode || !gPlayerOnIce || gPlayer.actionHandler != CONTROLLER_INPUT || (gPlayer.flags & PLAYER_RIDING_HORSE)) {

        if (isSkating) {
            stopSkating();
        }

        return FALSE;

    }

    if (!isSkating) {

        // from a walk or a run into the glide
        start = getMovementVectorFromDirection(gPlayer.velocity, gPlayer.direction, 0.0f);
        velocityX = start.x;
        velocityZ = start.z;
        triedToMove = FALSE;
        strokeTimer = 0;
        isSkating = TRUE;

    }

    // the game's collision between people has stopped the player
    if (triedToMove && player->coordinates.x == lastX && player->coordinates.z == lastZ) {
        bounceOffSkater();
        bumped = TRUE;
    }

    if (handleSkatingButtons()) {
        velocityX = 0.0f;
        velocityZ = 0.0f;
    } else {
        if (!bumped) {
            steer();
        }
        keepInsideRailing();
    }

    triedToMove = velocityX != 0.0f || velocityZ != 0.0f;
    lastX = player->coordinates.x;
    lastZ = player->coordinates.z;

    // the railing is dealt with here: the game's own way round walls would turn the player
    enableEntityMovement(ENTITY_PLAYER, FALSE);
    setEntityMovementVector(ENTITY_PLAYER, velocityX, 0.0f, velocityZ, getLength(velocityX, velocityZ));

    holding = gPlayer.heldItem != 0;

    if (triedToMove) {
        faceVelocity(ENTITY_PLAYER, velocityX, velocityZ);
        holdPose(ENTITY_PLAYER, holding ? PLAYER_ANIMATION_40 : PLAYER_ANIMATION_16);
    } else {
        setEntityDirectionalAnimation(ENTITY_PLAYER, holding ? PLAYER_ANIMATION_24 : PLAYER_ANIMATION_0);
    }

    gPlayer.direction = convertScreenDirectionToWorldDirection(player->direction, MAIN_MAP_INDEX);
    gPlayer.velocity = 0.0f;
    gPlayer.animationHandler = ANIM_DEFAULT;
    playerIdleCounter = 0;

    updateHeldItemState();
    processToolUseState();

    return TRUE;

}

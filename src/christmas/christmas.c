#include "common.h"

#include "game/christmas.h"

#include "system/controller.h"
#include "system/entity.h"
#include "system/globalSprites.h"
#include "system/graphic.h"
#include "system/map.h"
#include "system/mapController.h"
#include "system/math.h"

#include "game/cutscenes.h"
#include "game/game.h"
#include "game/gameStatus.h"
#include "game/items.h"
#include "game/level.h"
#include "game/levelInteractions.h"
#include "game/npc.h"
#include "game/player.h"
#include "game/skating.h"
#include "game/time.h"
#include "game/weather.h"

#include "mainLoop.h"

#include "assetIndices/christmasTexts.h"
#include "assetIndices/cutscenes.h"
#include "assetIndices/entities.h"
#include "assetIndices/maps.h"
#include "assetIndices/sfxs.h"
#include "assetIndices/texts.h"

#include "data/animation/entityAnimationScripts/animationLabels/harvestSprite.h"
#include "game/santaSprite.h"

// Setting up the christmas game on a new save.
void startChristmasGame(void) {

    // this one ends after Winter 26.
    setLifeEventBit(CHRISTMAS_GAME);

    gSeason = WINTER;
    gSeasonTomorrow = WINTER;
    gDayOfMonth = CHRISTMAS_FIRST_DAY;
    gDayOfWeek = MONDAY;

    setLifeEventBit(MAYOR_TOUR);
    setLifeEventBit(BRIDGE_COMPLETED);
    setLifeEventBit(HOT_SPRINGS_COMPLETED);
    setLifeEventBit(KAREN_VINEYARD_INTRO);

    // Basil comes back in spring. Cliff has come and gone; without CLIFF_GONE, which brings a letter from him
    setLifeEventBit(BASIL_GONE);
    setLifeEventBit(CLIFF_ARRIVED);
    setLifeEventBit(CLIFF_LEAVING);

}

/* ---- the rink ------------------------------------------------------------ */

#define NOBODY 0xFF
#define SKATERS_MAX 4

// the villagers on the ice, by gChristmasSkaters. Who skates in which place is up to the cutscene
static const u8 skaters[][SKATERS_MAX] = {
    { NOBODY, NOBODY, NOBODY, NOBODY },
    { MAY, KENT, STU, NOBODY },
    { POPURI, GRAY, KAREN, KAI },
    { MAYOR_WIFE, MAYOR, MARIA, HARRIS },
    { KENT, STU, NOBODY, NOBODY },          // and Santa
};

u8 gChristmasSkaters;
u8 gChristmasCompanion;

static u8 getSkaters(void) {

    if (!ICE_RINK_DAY || !RINK_HOURS) {
        return 0;
    }

    return gDayOfMonth - CHRISTMAS_FIRST_DAY + 1;

}

// when the square is loaded, before the cutscene starts
void setupChristmasRink(void) {
    gChristmasSkaters = getSkaters();
}

// after the villagers have been given their places for the hour: whoever skates is nowhere else
void keepSkatersOffTheMaps(void) {

    u8 i;
    u8 company = getSkaters();

    for (i = 0; i < SKATERS_MAX; i++) {
        if (skaters[company][i] != NOBODY) {
            npcs[skaters[company][i]].flags &= ~NPC_ACTIVE;
        }
    }

}

/* ---- the villagers' lines ------------------------------------------------ */

#define ON_23 1
#define ON_24 2
#define ON_25 4
#define ON_26 8
#define EVERY_DAY 15

typedef struct {
    u8 npc;
    u8 firstText;           // one text for each of the days, in order
    u8 days;
} Villager;

// whoever skates all day has none: the rink has lines of its own
static const Villager villagers[] = {
    { MARIA, CHRISTMAS_TEXT_MARIA, ON_23 | ON_24 | ON_26 },
    { POPURI, CHRISTMAS_TEXT_POPURI, ON_23 | ON_25 | ON_26 },
    { ELLI, CHRISTMAS_TEXT_ELLI, EVERY_DAY },
    { ANN, CHRISTMAS_TEXT_ANN, EVERY_DAY },
    { KAREN, CHRISTMAS_TEXT_KAREN, ON_23 | ON_26 },
    { HARRIS, CHRISTMAS_TEXT_HARRIS, ON_23 | ON_24 | ON_26 },
    { GRAY, CHRISTMAS_TEXT_GRAY, EVERY_DAY },
    { JEFF, CHRISTMAS_TEXT_JEFF, EVERY_DAY },
    { KAI, CHRISTMAS_TEXT_KAI, ON_23 | ON_25 | ON_26 },
    { MAYOR, CHRISTMAS_TEXT_MAYOR, ON_23 | ON_24 | ON_26 },
    { MAYOR_WIFE, CHRISTMAS_TEXT_MAYOR_WIFE, ON_23 | ON_24 | ON_26 },
    { LILLIA, CHRISTMAS_TEXT_LILLIA, EVERY_DAY },
    { ELLEN, CHRISTMAS_TEXT_ELLEN, EVERY_DAY },
    { DOUG, CHRISTMAS_TEXT_DOUG, ON_23 | ON_24 | ON_25 },
    { GOTZ, CHRISTMAS_TEXT_GOTZ, EVERY_DAY },
    { SASHA, CHRISTMAS_TEXT_SASHA, EVERY_DAY },
    { POTION_SHOP_DEALER, CHRISTMAS_TEXT_POTION_SHOP_DEALER, EVERY_DAY },
    { KENT, CHRISTMAS_TEXT_KENT, ON_24 | ON_25 },
    { STU, CHRISTMAS_TEXT_STU, ON_24 | ON_25 },
    { MIDWIFE, CHRISTMAS_TEXT_MIDWIFE, EVERY_DAY },
    { MAY, CHRISTMAS_TEXT_MAY, ON_24 | ON_25 | ON_26 },
    { RICK, CHRISTMAS_TEXT_RICK, ON_23 | ON_24 | ON_26 },
    { PASTOR, CHRISTMAS_TEXT_PASTOR, EVERY_DAY },
    { SAIBARA, CHRISTMAS_TEXT_SAIBARA, EVERY_DAY },
    { DUKE, CHRISTMAS_TEXT_DUKE, EVERY_DAY },
    { CARPENTER_1, CHRISTMAS_TEXT_CARPENTER_1, EVERY_DAY },
    { MASTER_CARPENTER, CHRISTMAS_TEXT_MASTER_CARPENTER, EVERY_DAY },
    { HARVEST_SPRITE_1, CHRISTMAS_TEXT_HARVEST_SPRITE_1, EVERY_DAY },
    { HARVEST_SPRITE_2, CHRISTMAS_TEXT_HARVEST_SPRITE_2, EVERY_DAY },
    { HARVEST_SPRITE_3, CHRISTMAS_TEXT_HARVEST_SPRITE_3, EVERY_DAY },
    { SYDNEY, CHRISTMAS_TEXT_SYDNEY, EVERY_DAY },
    { BARLEY, CHRISTMAS_TEXT_BARLEY, EVERY_DAY },
};

static u8 lineDay;
static bool saidLine[MAX_NPCS];

// the first time on a day, and then every second time: the others are the villager's usual words.
// Leaves the box open and returns TRUE
// at the end of the last day, or at 6:00 if the player was up until then
bool isChristmasOver(void) {

    if (gSeason != WINTER || !checkLifeEventBit(CHRISTMAS_GAME) || !(gDayOfMonth == 26 || (gDayOfMonth == 27 && gHour == 6))) {
        return FALSE;
    }

    // the diary has the morning of the 26th: whoever loads it hears everybody again
    lineDay = 0;

    return TRUE;

}

bool sayChristmasLine(u8 npc) {

    u8 i, j;
    u8 day = gDayOfMonth - CHRISTMAS_FIRST_DAY;
    u8 text;

    if (!CHRISTMAS_DAYS) {
        return FALSE;
    }

    if (lineDay != gDayOfMonth) {
        lineDay = gDayOfMonth;
        for (i = 0; i < MAX_NPCS; i++) {
            saidLine[i] = FALSE;
        }
    }

    for (i = 0; i < sizeof(villagers) / sizeof(villagers[0]); i++) {

        if (villagers[i].npc != npc || !(villagers[i].days & (1 << day))) {
            continue;
        }

        saidLine[npc] = !saidLine[npc];

        if (!saidLine[npc]) {
            return FALSE;
        }

        text = villagers[i].firstText;

        for (j = 0; j < day; j++) {
            if (villagers[i].days & (1 << j)) {
                text++;
            }
        }

        // 0: the box with room for a portrait
        showTextBox(0, CHRISTMAS_TEXT_INDEX, text, 0, 2);
        return TRUE;

    }

    return FALSE;

}

// the hole in the harvest sprites' cave lets the player in, but not at the first press
bool showSantasHole(void) {

    if (checkLifeEventBit(FOUND_SANTAS_HOLE)) {
        return FALSE;
    }

    setLifeEventBit(FOUND_SANTAS_HOLE);
    showTextBox(1, CHRISTMAS_TEXT_INDEX, CHRISTMAS_TEXT_HOLE, 0, 2);

    return TRUE;

}

/* ---- for tuning ---------------------------------------------------------- */

// Santa's presents, a different one each year in turn
static const u8 presents[] = {
    CAKE_HELD_ITEM,
    MOONLIGHT_STONE_HELD_ITEM,
    HIGH_QUALITY_WOOL_HELD_ITEM,
};

#define TALK_DISTANCE 24.0f     // how far in front of the player somebody is looked for
#define TALK_REACH 22.0f        // and how far from there they may be
#define TALK_FRAMES 45          // how long somebody goes on facing the player afterwards
// in steps of the main loop, two drawn frames each
#define BLOCKED_FRAMES 8

/* ---- doors, and things to look at ---------------------------------------- */

typedef struct {
    u8 map;
    u8 interaction;
    u8 spawnPoint;
    u8 door;
} SantaExit;

// a door opens with A: the slot of the map addition that shows the doorway (level.c)
#define NO_DOOR 0xFF

static const SantaExit exits[] = {
    { SANTA_TUNNEL, 1, HARVEST_SPRITE_CAVE_SPAWN_POINT_2, NO_DOOR },
    { SANTA_TUNNEL, 2, SANTA_VILLAGE_SPAWN_POINT_1, NO_DOOR },
    { SANTA_VILLAGE, 1, SANTA_TUNNEL_SPAWN_POINT_2, NO_DOOR },
    { SANTA_VILLAGE, 2, SANTA_WORKSHOP_SPAWN_POINT_1, SANTA_WORKSHOP_DOOR },
    { SANTA_VILLAGE, 3, SANTA_HOUSE_SPAWN_POINT_1, SANTA_HOUSE_DOOR },
    { SANTA_WORKSHOP, 1, SANTA_VILLAGE_SPAWN_POINT_2, NO_DOOR },
    { SANTA_HOUSE, 1, SANTA_VILLAGE_SPAWN_POINT_3, NO_DOOR },
};

typedef struct {
    u8 map;
    u8 interaction;
    u8 text;
    u8 textAfter;           // when the work is done
} SantaThing;

static const SantaThing things[] = {
    { SANTA_VILLAGE, 16, CHRISTMAS_TEXT_TREE, CHRISTMAS_TEXT_TREE },
    { SANTA_VILLAGE, 17, CHRISTMAS_TEXT_SLEIGH, CHRISTMAS_TEXT_SLEIGH_AFTER },
    { SANTA_WORKSHOP, 16, CHRISTMAS_TEXT_BENCH, CHRISTMAS_TEXT_BENCH_AFTER },
    { SANTA_WORKSHOP, 17, CHRISTMAS_TEXT_SACK, CHRISTMAS_TEXT_SACK_AFTER },
    { SANTA_WORKSHOP, 18, CHRISTMAS_TEXT_LETTERS, CHRISTMAS_TEXT_LETTERS_AFTER },
    { SANTA_WORKSHOP, 19, CHRISTMAS_TEXT_TOY_SHELVES, CHRISTMAS_TEXT_TOY_SHELVES_AFTER },
    { SANTA_HOUSE, 16, CHRISTMAS_TEXT_FIRE, CHRISTMAS_TEXT_FIRE },
    { SANTA_HOUSE, 17, CHRISTMAS_TEXT_LIST, CHRISTMAS_TEXT_LIST },
    { SANTA_HOUSE, 18, CHRISTMAS_TEXT_PIE, CHRISTMAS_TEXT_PIE },
    { SANTA_HOUSE, 19, CHRISTMAS_TEXT_SMALL_TREE, CHRISTMAS_TEXT_SMALL_TREE },
};

static bool isSomebodyInFront(void);

bool handleSantaLevelInteractions(u16 mapIndex, u8 levelInteractionIndex, LevelInteractionsInfo *info) {

    u8 i;
    u8 text;

    for (i = 0; i < sizeof(exits) / sizeof(exits[0]); i++) {
        if (exits[i].map == mapIndex && exits[i].interaction == levelInteractionIndex) {

            if (exits[i].door != NO_DOOR) {

                if (!checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
                    return FALSE;
                }

                // he was up all night
                if (exits[i].door == SANTA_HOUSE_DOOR && CHRISTMAS_DAY) {
                    showTextBox(1, CHRISTMAS_TEXT_INDEX, CHRISTMAS_TEXT_DOOR_LOCKED, 0, 2);
                    return TRUE;
                }

                info->mapAdditionsIndex = exits[i].door;
                info->interactionSfxIndex = DOOR_OPEN_SFX;

            }

            setSpawnPoint(exits[i].spawnPoint);
            return TRUE;
        }
    }

    // an elf at a bench comes before the bench
    if (!checkButtonPressed(CONTROLLER_1, BUTTON_A) || isSomebodyInFront()) {
        return FALSE;
    }

    for (i = 0; i < sizeof(things) / sizeof(things[0]); i++) {
        if (things[i].map == mapIndex && things[i].interaction == levelInteractionIndex) {

            text = AFTER_CHRISTMAS ? things[i].textAfter : things[i].text;

            if (text == CHRISTMAS_TEXT_SLEIGH && !CHRISTMAS_EVE) {
                text = CHRISTMAS_TEXT_SLEIGH_EARLY;
            }

            showTextBox(1, CHRISTMAS_TEXT_INDEX, text, 0, 2);
            return TRUE;
        }
    }

    return FALSE;

}

/* ---- his visit ----------------------------------------------------------- */

#define GIFT_ENTITY 46          // one of the places for items. In a villager's the colours don't fit
#define GIFT_ANIMATION 99       // the red sack of the held items
// at the foot of the bed. christmas.cutscene puts it in the same place
#define GIFT_X -140.0f
#define GIFT_Z -88.0f

static bool isGiftHere;
static bool isGiftOpen;

#define STAYED_UP (gDayOfMonth == 25 && gHour == 6)

bool isSantaComing(void) {
    return gSeason == WINTER && (gDayOfMonth == 24 || STAYED_UP) && !checkLifeEventBit(SANTA_CAME);
}

// at the end of every day, before the date changes, or after it if the player was up until 6:00
bool startSantasVisit(void) {

    if (!isSantaComing()) {
        return FALSE;
    }

    setLifeEventBit(SANTA_CAME);

    if (STAYED_UP) {
        setLifeEventBit(STAYED_UP_FOR_SANTA);
    } else {
        clearLifeEventBit(STAYED_UP_FOR_SANTA);
    }

    gCutsceneIndex = CUTSCENE_SANTAS_VISIT;
    loadCutscene(FALSE);
    gCutsceneFlags |= CUTSCENE_SUPPRESS_NPC_SETUP;

    return TRUE;

}

// it stays until it is opened
static void setupGift(void) {

    isGiftOpen = FALSE;
    isGiftHere = gBaseMapIndex == HOUSE && checkLifeEventBit(SANTA_CAME) && !checkLifeEventBit(GOT_SANTAS_PRESENT);

    if (!isGiftHere) {
        return;
    }

    loadEntity(GIFT_ENTITY, ENTITY_ASSET_STATIC_ITEM, TRUE);
    setEntityCollidable(GIFT_ENTITY, TRUE);
    setEntityYMovement(GIFT_ENTITY, TRUE);
    setCameraTrackingEntity(GIFT_ENTITY, FALSE);
    setEntityColor(GIFT_ENTITY, globalLightingRGBA.r, globalLightingRGBA.g, globalLightingRGBA.b, globalLightingRGBA.a);
    setEntityCoordinates(GIFT_ENTITY, GIFT_X, getTerrainHeightAtPosition(MAIN_MAP_INDEX, GIFT_X, GIFT_Z), GIFT_Z);
    setEntityAnimation(GIFT_ENTITY, GIFT_ANIMATION);

}

static bool isInReach(u8 entity);

static bool openGift(void) {

    u8 text;

    if (!isGiftHere || isGiftOpen || gBaseMapIndex != HOUSE || !isInReach(GIFT_ENTITY)) {
        return FALSE;
    }

    if (gPlayer.heldItem) {
        text = CHRISTMAS_TEXT_GIFT_HANDS_FULL;
    } else {
        text = checkLifeEventBit(STAYED_UP_FOR_SANTA) ? CHRISTMAS_TEXT_GIFT_STAYED_UP : CHRISTMAS_TEXT_GIFT;
        isGiftOpen = TRUE;
    }

    showTextBox(1, CHRISTMAS_TEXT_INDEX, text, 0, 2);

    return TRUE;

}

// the card has been read: what is in it
static void updateGift(void) {

    if (!isGiftOpen || mainLoopCallbackCurrentIndex != MAIN_GAME) {
        return;
    }

    isGiftOpen = FALSE;
    isGiftHere = FALSE;
    deactivateEntity(GIFT_ENTITY);

    gPlayer.heldItem = presents[(gYear - 1) % (sizeof(presents) / sizeof(presents[0]))];
    initializePlayerHeldItem();
    setLifeEventBit(GOT_SANTAS_PRESENT);

}

/* ---- people -------------------------------------------------------------- */

typedef struct {
    u8 animation;
    u8 direction;
    u8 speed;
    s16 count;
} PersonStep;

typedef struct {
    u8 map;
    bool isSanta;           // or a harvest sprite
    u8 when;
    s16 x;
    s16 z;
    u8 text;
    const PersonStep *steps;
} Person;

#define ALWAYS 0
#define AT_HOME 1       // but for Christmas Eve, and while he skates
#define ON_CHRISTMAS_EVE 2

#define WALK 4          // the villagers' speed
#define END { 0, 0, 0, 0 }

#define SPRITE_STANDS(direction, frames) { HARVEST_SPRITE_ANIMATION_0, direction, 0, frames }
#define SPRITE_WALKS(direction, units) { HARVEST_SPRITE_ANIMATION_8, direction, WALK, units }

static const PersonStep worksAtBench1[] = { SPRITE_STANDS(DIRECTION_S, 200), SPRITE_STANDS(DIRECTION_SE, 60), END };
static const PersonStep worksAtBench2[] = { SPRITE_STANDS(DIRECTION_S, 140), SPRITE_STANDS(DIRECTION_SW, 80), END };
static const PersonStep worksAtBench3[] = { SPRITE_STANDS(DIRECTION_SW, 50), SPRITE_STANDS(DIRECTION_S, 170), END };

// between the sack and the middle of the floor
static const PersonStep fillsSack[] = {
    SPRITE_STANDS(DIRECTION_E, 120),
    SPRITE_WALKS(DIRECTION_W, 64),
    SPRITE_STANDS(DIRECTION_SW, 90),
    SPRITE_WALKS(DIRECTION_E, 64),
    END
};

// all six, when the work is done
static const PersonStep rests[] = { SPRITE_STANDS(DIRECTION_SE, 220), SPRITE_STANDS(DIRECTION_S, 90), SPRITE_STANDS(DIRECTION_SW, 60), END };

static const PersonStep santaAtHome[] = {
    { SANTA_ANIMATION_STANDING_DIRECTIONAL, DIRECTION_S, 0, 180 },
    { SANTA_ANIMATION_LAUGHING_DIRECTIONAL, DIRECTION_SE, 0, 3 },
    { SANTA_ANIMATION_STANDING_DIRECTIONAL, DIRECTION_SE, 0, 120 },
    END
};

static const PersonStep santaBySleigh[] = {
    { SANTA_ANIMATION_SACK_STANDING_DIRECTIONAL, DIRECTION_SE, 0, 240 },
    { SANTA_ANIMATION_SACK_STANDING_DIRECTIONAL, DIRECTION_S, 0, 120 },
    END
};

static const Person people[] = {

    { SANTA_WORKSHOP, FALSE, ALWAYS, -128, -128, CHRISTMAS_TEXT_ELF_1, worksAtBench1 },
    { SANTA_WORKSHOP, FALSE, ALWAYS, -64, -128, CHRISTMAS_TEXT_ELF_2, worksAtBench2 },
    { SANTA_WORKSHOP, FALSE, ALWAYS, 0, -128, CHRISTMAS_TEXT_ELF_3, worksAtBench3 },
    { SANTA_WORKSHOP, FALSE, ALWAYS, -128, 0, CHRISTMAS_TEXT_ELF_4, worksAtBench2 },
    { SANTA_WORKSHOP, FALSE, ALWAYS, -32, 0, CHRISTMAS_TEXT_ELF_5, worksAtBench1 },
    { SANTA_WORKSHOP, FALSE, ALWAYS, 64, 64, CHRISTMAS_TEXT_ELF_6, fillsSack },

    { SANTA_HOUSE, TRUE, AT_HOME, -32, 0, 0, santaAtHome },
    { SANTA_VILLAGE, TRUE, ON_CHRISTMAS_EVE, -64, 208, 0, santaBySleigh },

};

#define PEOPLE_MAX 8            // entities 21 to 28, a villager's memory each

typedef struct {
    const Person *person;
    const PersonStep *steps;
    u8 entity;
    u8 step;
    s16 count;
    u8 hidden;
    u8 talking;
    u8 blocked;
    f32 moved;
    f32 lastX;
    f32 lastZ;
} PersonState;

static PersonState states[PEOPLE_MAX];
static u8 peopleCount;
static u8 peopleMap = 0xFF;

static u8 santaLine;

static void play(u8 entity, u16 animation, u8 worldDirection) {

    setEntityDirection(entity, convertWorldDirectionToScreenDirection(worldDirection, MAIN_MAP_INDEX));
    setEntityDirectionalAnimation(entity, animation);
    entities[entity].animationIndices.nextAnimationIndex = 0xFFFF;

}

// a one-shot, or a round of a loop, is over
static bool playedOnce(u8 entity) {

    if (entities[entity].animationIndices.nextAnimationIndex != 0xFFFF && checkEntityAnimationStateChanged(entity)) {
        globalSprites[entities[entity].globalSpriteIndex].stateFlags &= ~SPRITE_ANIMATION_CYCLE_ENDED;
        return TRUE;
    }

    return FALSE;

}

static void startStep(PersonState *p) {

    const PersonStep *s = &p->steps[p->step];

    if (s->count == 0) {
        p->step = 0;
        s = p->steps;
    }

    p->count = s->count;
    p->hidden = 0;
    p->blocked = 0;
    p->moved = 0.0f;
    p->lastX = entities[p->entity].coordinates.x;
    p->lastZ = entities[p->entity].coordinates.z;

    play(p->entity, s->animation, s->direction);

}

static bool isPresent(const Person *m) {

    if (m->map != gBaseMapIndex) {
        return FALSE;
    }

    switch (m->when) {
        case AT_HOME:
            return !CHRISTMAS_EVE && !SANTA_IS_SKATING;
        case ON_CHRISTMAS_EVE:
            return CHRISTMAS_EVE;
    }

    return TRUE;

}

// after the villagers of the map, every time one is loaded
void setupChristmasPeople(void) {

    u8 i;
    const Person *m;
    PersonState *p;

    peopleCount = 0;
    peopleMap = gBaseMapIndex;

    // before Christmas Eve: he comes again
    if (gSeason != WINTER || gDayOfMonth < 24) {
        clearLifeEventBit(SANTA_CAME);
        clearLifeEventBit(GOT_SANTAS_PRESENT);
    }

    setupGift();

    for (i = 0; i < sizeof(people) / sizeof(people[0]) && peopleCount < PEOPLE_MAX; i++) {

        m = &people[i];

        if (!isPresent(m)) {
            continue;
        }

        p = &states[peopleCount];
        p->person = m;
        p->steps = !m->isSanta && AFTER_CHRISTMAS ? rests : m->steps;
        p->entity = ENTITY_NPC_BASE + peopleCount;
        p->step = 0;
        p->talking = 0;
        peopleCount++;

        loadEntity(p->entity, m->isSanta ? ENTITY_ASSET_SANTA : ENTITY_ASSET_HARVEST_SPRITE, TRUE);
        setEntityCollidable(p->entity, TRUE);
        setEntityTracksCollisions(p->entity, TRUE);
        setEntityYMovement(p->entity, TRUE);
        setCameraTrackingEntity(p->entity, FALSE);
        setEntityColor(p->entity, globalLightingRGBA.r, globalLightingRGBA.g, globalLightingRGBA.b, globalLightingRGBA.a);
        setEntityCoordinates(p->entity, m->x, getTerrainHeightAtPosition(MAIN_MAP_INDEX, m->x, m->z), m->z);

        startStep(p);

    }

}

static bool isInReach(u8 entity) {

    Vec3f vec = getMovementVectorFromDirection(TALK_DISTANCE, gPlayer.direction, 0.0f);
    f32 dx = entities[entity].coordinates.x - entities[ENTITY_PLAYER].coordinates.x - vec.x;
    f32 dz = entities[entity].coordinates.z - entities[ENTITY_PLAYER].coordinates.z - vec.z;

    return -TALK_REACH < dx && dx < TALK_REACH && -TALK_REACH < dz && dz < TALK_REACH;

}

static PersonState *findPersonInFront(void) {

    u8 i;

    if (peopleMap != gBaseMapIndex) {
        return NULL;
    }

    for (i = 0; i < peopleCount; i++) {
        if (isInReach(states[i].entity)) {
            return &states[i];
        }
    }

    return NULL;

}

static bool isSomebodyInFront(void) {
    return findPersonInFront() != NULL;
}

static u8 getSantaText(void) {

    if (!checkLifeEventBit(MET_SANTA)) {
        setLifeEventBit(MET_SANTA);
        return CHRISTMAS_TEXT_SANTA_FIRST;
    }

    if (CHRISTMAS_EVE) {
        return CHRISTMAS_TEXT_SANTA_EVE;
    }

    if (AFTER_CHRISTMAS) {
        return CHRISTMAS_TEXT_SANTA_AFTER;
    }

    // his list, and then three more
    santaLine = (santaLine + 1) % 4;

    return santaLine == 1 ? CHRISTMAS_TEXT_SANTA_LIST : CHRISTMAS_TEXT_SANTA_1 + (santaLine + 2) % 4;

}

static u8 getElfText(u8 text) {

    if (CHRISTMAS_DAY) {
        return CHRISTMAS_TEXT_ELVES_25 + text - CHRISTMAS_TEXT_ELF_1;
    }

    if (AFTER_CHRISTMAS) {
        // the first one knows where he is
        if (text == CHRISTMAS_TEXT_ELF_1 && SANTA_IS_SKATING) {
            return CHRISTMAS_TEXT_ELF_SANTA_IS_OUT;
        }
        return CHRISTMAS_TEXT_ELVES_26 + text - CHRISTMAS_TEXT_ELF_1;
    }

    return text;

}

// A, before the game's own things to do with it
bool talkToChristmasPeople(void) {

    PersonState *p;
    u8 text;

    if (!checkButtonPressed(CONTROLLER_1, BUTTON_A)) {
        return FALSE;
    }

    if (openGift()) {
        return TRUE;
    }

    if (!IS_SANTA_LEVEL(gBaseMapIndex)) {
        return FALSE;
    }

    p = findPersonInFront();

    if (p == NULL) {
        return FALSE;
    }

    if (p->person->isSanta) {
        text = getSantaText();
    } else {
        text = getElfText(p->person->text);
    }

    p->talking = TALK_FRAMES;
    // 0: the box with room for a portrait, which all their texts have
    showTextBox(0, CHRISTMAS_TEXT_INDEX, text, 0, 2);

    return TRUE;

}

static void updatePerson(PersonState *p) {

    const PersonStep *s = &p->steps[p->step];
    f32 dx, dz, left, speed;
    Vec3f vec;

    if (p->talking) {

        if (p->talking == TALK_FRAMES) {
            // the first animation of both is standing
            play(p->entity, 0, (gPlayer.direction + 4) % 8);
        }

        if (mainLoopCallbackCurrentIndex == MAIN_GAME && --p->talking == 0) {
            p->lastX = entities[p->entity].coordinates.x;
            p->lastZ = entities[p->entity].coordinates.z;
            play(p->entity, s->animation, s->direction);
        } else if (p->talking == TALK_FRAMES) {
            p->talking--;
        }

        return;

    }

    if (s->speed == 0) {

        if (playedOnce(p->entity)) {
            p->count--;
        } else if (entities[p->entity].animationIndices.nextAnimationIndex == 0xFFFF) {
            // out of sight, where the engine plays nothing: go on anyway
            if (++p->hidden >= (s->count > 4 ? 1 : 40)) {
                p->hidden = 0;
                p->count--;
            }
        }

        if (p->count <= 0) {
            p->step++;
            startStep(p);
        }

        return;

    }

    // what they really moved: somebody may be in the way
    dx = entities[p->entity].coordinates.x - p->lastX;
    dz = entities[p->entity].coordinates.z - p->lastZ;
    dx = (dx < 0 ? -dx : dx) + (dz < 0 ? -dz : dz);
    p->lastX = entities[p->entity].coordinates.x;
    p->lastZ = entities[p->entity].coordinates.z;
    p->moved += dx;

    left = s->count - p->moved;
    speed = s->speed / 4.0f;

    if (left < 0.01f) {
        p->step++;
        startStep(p);
        return;
    }

    // blocked: stand (the animation before every walking one), and try again
    if (dx < 0.1f) {
        if (p->blocked < BLOCKED_FRAMES && ++p->blocked == BLOCKED_FRAMES) {
            play(p->entity, s->animation - 8, s->direction);
        }
    } else {
        if (p->blocked == BLOCKED_FRAMES) {
            play(p->entity, s->animation, s->direction);
        }
        p->blocked = 0;
    }

    vec = getMovementVectorFromDirection(left < speed ? left : speed, s->direction, 0.0f);
    setEntityMovementVector(p->entity, vec.x, vec.y, vec.z, speed);

}

// every step of the main loop
void updateChristmas(void) {

    u8 i;

    if (peopleMap != gBaseMapIndex) {
        return;
    }

    updateGift();

    for (i = 0; i < peopleCount; i++) {
        updatePerson(&states[i]);
    }

}

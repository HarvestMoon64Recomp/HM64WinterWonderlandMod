#include "modding.h"
#include "recomputils.h"
#include "common.h"

#include "ld_symbols.h"
#include "mainLoop.h"

#include "system/audio.h"
#include "system/controller.h"
#include "system/cutscene.h"
#include "system/entity.h"
#include "system/globalSprites.h"
#include "system/graphic.h"
#include "system/map.h"
#include "system/mapController.h"
#include "system/message.h"

#include "game/animals.h"
#include "game/christmas.h"
#include "game/cutscenes.h"
#include "game/game.h"
#include "game/gameAudio.h"
#include "game/gameStatus.h"
#include "game/items.h"
#include "game/level.h"
#include "game/levelInteractions.h"
#include "game/npc.h"
#include "game/player.h"
#include "game/santaSprite.h"
#include "game/skating.h"
#include "game/snowballFight.h"
#include "game/snowballSprites.h"
#include "game/time.h"
#include "game/title.h"
#include "game/transition.h"
#include "game/weather.h"

#include "buffers/buffers.h"

#include "assetIndices/cutscenes.h"
#include "assetIndices/dialogues.h"
#include "assetIndices/entities.h"
#include "assetIndices/maps.h"
#include "assetIndices/sequences.h"
#include "assetIndices/sfxs.h"
#include "assetIndices/texts.h"

#include "modAssets.h"

/* ---- numbers that are only known when the game runs ---------------------- */

u16 CHRISTMAS_TEXT_INDEX;
u16 SNOWBALL_TEXT_INDEX;
u16 DIALOGUE_SNOWBALL;
u16 ENTITY_ASSET_SANTA;
u16 ENTITY_ASSET_SNOWBALL;

static u16 christmasCutscenes;
static u16 snowballCutscenes;

/* ---- the game's own, without a declaration in its headers ----------------- */

extern u8 defaultMapRotations[];
extern Vec4c defaultLevelLightingRGBA[];
extern u8 levelFlags[];
extern u8 levelToMusicMappings[][8];
extern volatile u8 spawnPointToMap[];

extern s16 D_80182D8C;
extern s16 D_8018A062;
extern s16 D_80237A20;

extern void initializeCutscene(u16 bank);
// resetHorseLocation() in the decomp
extern void setHorseLocation(u8 mapIndex);

// static in levelInteractions.c, and not among the recomp's symbols
#define levelInteractionsInfo (*(LevelInteractionsInfo*)0x80126560)

/* ---- places ---------------------------------------------------------------- */

extern MapDataAddress mapDataAddresses[MAX_MAP_ADDRESSES];

// the game's own, whose textures winter.c gives to the square in the other seasons
MapDataAddress originalSquareWinter;

#define FIRST_SPAWN_POINT SANTA_TUNNEL_SPAWN_POINT_1

typedef struct {
    u8 map;
    u8 direction;
    s16 x;
    s16 z;
} SpawnPoint;

static const SpawnPoint spawnPoints[] = {
    { SANTA_TUNNEL, DIRECTION_W, 96, -128 },
    { SANTA_TUNNEL, DIRECTION_N, -128, 96 },
    { SANTA_VILLAGE, DIRECTION_S, -32, -128 },
    { SANTA_VILLAGE, DIRECTION_E, -256, 64 },
    { SANTA_VILLAGE, DIRECTION_S, -256, -288 },
    { SANTA_WORKSHOP, DIRECTION_W, 160, -32 },
    { SANTA_HOUSE, DIRECTION_N, -32, 96 },
    { HARVEST_SPRITE_CAVE, DIRECTION_E, -144, -80 },
};

#define SPAWN_POINTS (sizeof(spawnPoints) / sizeof(spawnPoints[0]))

// The game's tables have room for the four maps, and behind spawnPointToMap[] are 204 bytes that nothing uses.
static void addPlaces(void) {

    u8 i, j;

    SET_MAP(SANTA_TUNNEL, santaTunnelMap);
    SET_MAP(SANTA_VILLAGE, santaVillageMap);
    SET_MAP(SANTA_WORKSHOP, santaWorkshopMap);
    SET_MAP(SANTA_HOUSE, santaHouseMap);

    // the rink is a map addition of it. Without that it looks as before
    originalSquareWinter = mapDataAddresses[SQUARE_WINTER];
    SET_MAP(SQUARE_WINTER, squareWinterOvalMap);

    for (i = SANTA_TUNNEL; i <= SANTA_HOUSE; i++) {

        defaultMapRotations[i] = MAP_ROTATION_SW;
        levelFlags[i] = LEVEL_INDOOR_BUILDING;

        defaultLevelLightingRGBA[i].r = 255;
        defaultLevelLightingRGBA[i].g = 255;
        defaultLevelLightingRGBA[i].b = 255;
        defaultLevelLightingRGBA[i].a = 255;

        for (j = 0; j < 8; j++) {
            levelToMusicMappings[i][j] = SANTA_VILLAGE_THEME;
        }

    }

    // the clearing is outside, but without time, weather and seasons. It is always evening
    levelFlags[SANTA_VILLAGE] = 0;
    defaultLevelLightingRGBA[SANTA_VILLAGE].r = 152;
    defaultLevelLightingRGBA[SANTA_VILLAGE].g = 164;
    defaultLevelLightingRGBA[SANTA_VILLAGE].b = 216;

    for (i = 0; i < SPAWN_POINTS; i++) {
        spawnPointToMap[FIRST_SPAWN_POINT + i] = spawnPoints[i].map;
    }

}

static u16 playerSpawnPoint;
static bool isPlayerPlaced;

RECOMP_HOOK("setupPlayerEntity")
void christmasRememberSpawnPoint(u16 spawnPoint, u8 resetPlayer) {
    playerSpawnPoint = spawnPoint;
    isPlayerPlaced = resetPlayer != 0;
}

// the tables of coordinates and directions have no room
RECOMP_HOOK_RETURN("setupPlayerEntity")
void christmasPlacePlayer(void) {

    const SpawnPoint* point;

    if (!isPlayerPlaced || playerSpawnPoint < FIRST_SPAWN_POINT || playerSpawnPoint >= FIRST_SPAWN_POINT + SPAWN_POINTS) {
        return;
    }

    point = &spawnPoints[playerSpawnPoint - FIRST_SPAWN_POINT];

    gPlayer.coordinates.x = point->x;
    gPlayer.coordinates.y = 0.0f;
    gPlayer.coordinates.z = point->z;
    gPlayer.direction = point->direction;

    setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(gPlayer.direction, MAIN_MAP_INDEX));
    setEntityCoordinates(ENTITY_PLAYER, gPlayer.coordinates.x, gPlayer.coordinates.y, gPlayer.coordinates.z);

}

RECOMP_HOOK_RETURN("initializeMapAdditionsForLevel")
void christmasMapAdditions(void) {

    if (gBaseMapIndex == SQUARE && gSeason == WINTER) {
        setMapAdditionSequenceStep(MAIN_MAP_INDEX, ICE_RINK_MAP_ADDITION, 0, ICE_RINK_MAP_ADDITION, 1);
    }

    if (gBaseMapIndex == SANTA_VILLAGE) {
        setMapAdditionSequenceStep(MAIN_MAP_INDEX, SANTA_WORKSHOP_DOOR, 0, SANTA_WORKSHOP_DOOR, 1);
        setMapAdditionSequenceStep(MAIN_MAP_INDEX, SANTA_HOUSE_DOOR, 0, SANTA_HOUSE_DOOR, 1);
    }

}

RECOMP_HOOK_RETURN("setAdditionalMapAdditionsForLevel")
void christmasShowRink(void) {
    if (gBaseMapIndex == SQUARE && ICE_RINK_DAY) {
        setStaticMapAddition(MAIN_MAP_INDEX, ICE_RINK_MAP_ADDITION);
    }
}

/* ---- weather and music --------------------------------------------------- */

RECOMP_HOOK_RETURN("setForecast")
void christmasForecast(void) {
    // it always snows on Christmas Day
    if (CHRISTMAS_EVE) {
        gForecast = SNOW;
    }
}

RECOMP_HOOK_RETURN("setLevelAudio")
void christmasLevelAudio(void) {

    if (!IS_SANTA_LEVEL(gBaseMapIndex)) {
        return;
    }

    gAudioSequenceVolume = gBaseMapIndex == SANTA_TUNNEL ? SANTA_TUNNEL_VOLUME : SANTA_VILLAGE_VOLUME;

    // the game itself is silent before 6:00
    if (gCurrentAudioSequenceIndex != SANTA_VILLAGE_THEME) {
        gCurrentAudioSequenceIndex = SANTA_VILLAGE_THEME;
        setCurrentAudioSequence(gCurrentAudioSequenceIndex);
    }

}

static bool isSongKept;

// before 6:00 the game stops the music everywhere, once
RECOMP_HOOK("handleTimeUpdates")
void christmasKeepSong(void) {
    isSongKept = IS_SANTA_LEVEL(gBaseMapIndex) && !checkDailyEventBit(PREDAWN_AUDIO_STOPPED);
    if (isSongKept) {
        setDailyEventBit(PREDAWN_AUDIO_STOPPED);
    }
}

RECOMP_HOOK_RETURN("handleTimeUpdates")
void christmasKeptSong(void) {
    if (isSongKept) {
        clearDailyEventBit(PREDAWN_AUDIO_STOPPED);
        isSongKept = FALSE;
    }
}

/* ---- people ---------------------------------------------------------------- */

RECOMP_HOOK_RETURN("setNPCSpawningLocations")
void christmasLocations(void) {

    // their Saturdays out are on the ice, where the cutscene has its own company
    if (ICE_RINK_DAY && gDayOfWeek == SATURDAY && gWeather == SUNNY && 8 < gHour && gHour < 15) {
        npcs[KENT].flags &= ~NPC_ACTIVE;
        npcs[STU].flags &= ~NPC_ACTIVE;
    }

    keepSkatersOffTheMaps();

}

// after the villagers have got their places in memory
RECOMP_HOOK_RETURN("setupActiveNPCs")
void christmasPeople(void) {
    setupChristmasPeople();
}

/* ---- a new game ------------------------------------------------------------ */

static bool isNewGame;

RECOMP_HOOK("initializeNewGameState")
void christmasNewGame(void) {
    isNewGame = TRUE;
}

RECOMP_HOOK("loadGameFromSram")
void christmasOldGame(void) {
    isNewGame = FALSE;
}

// after the names, or after a diary was opened
RECOMP_HOOK("startGame")
void christmasStartGame(void) {
    if (isNewGame) {
        startChristmasGame();
        isNewGame = FALSE;
    }
}

/* ---- cutscenes: how they start ------------------------------------------- */

// what the rest of the mod calls loadCutscene(): recomp/include/game/cutscenes.h
void loadModCutscene(bool morningVisit) {

    initializeCutscene(gCutsceneIndex >= CUTSCENE_SNOWBALL_INVITATION ? snowballCutscenes : christmasCutscenes);

    if (gCutsceneIndex == CUTSCENE_CHRISTMAS_EVE) {
        setDailyEventBit(CUTSCENE_AUDIO_OVERRIDE);
    }

}

static void changeScene(u16 cutscene, u16 spawnPoint) {
    setSpawnPoint(spawnPoint);
    gCutsceneIndex = cutscene;
    loadModCutscene(FALSE);
    loadMapAtSpawnPoint(spawnPoint);
}

#undef loadCutscene

// the concert has another scene now, whether the player comes through the door or with their wife
RECOMP_HOOK_RETURN("loadCutscene")
void christmasConcert(void) {
    if (gCutsceneIndex == CUTSCENE_VILLAGE1_STARRY_NIGHT_FESTIVAL) {
        initializeCutsceneExecutors();
        gCutsceneIndex = CUTSCENE_CHRISTMAS_EVE;
        loadModCutscene(FALSE);
    }
}

static void prepareRink(void) {
    setupIceRink();
    // the cutscene of this mod has its own company for each day
    gRinkGuests = 0;
    setupChristmasRink();
}

// The game has no scene for the square on these days. This one runs beside the game for the whole visit
RECOMP_HOOK_RETURN("setLevelCutscene")
void christmasRink(void) {
    if (gBaseMapIndex == SQUARE && !(gCutsceneFlags & CUTSCENE_ACTIVE) && ICE_RINK_DAY) {
        prepareRink();
        gCutsceneIndex = CUTSCENE_CHRISTMAS_RINK;
        loadModCutscene(FALSE);
    }
}

static bool isFarmTaken;
static u16 farmSpawnPoint;

// Kent and Stu come before all the others who could visit the farm
RECOMP_HOOK("setFarmVisitCutscenes")
void christmasInvitation(bool morningVisit) {

    isFarmTaken = !morningVisit && !(gCutsceneFlags & CUTSCENE_ACTIVE) && checkLifeEventBit(MAYOR_TOUR) && startSnowballInvitation();

    // nobody comes when the player arrives here
    if (isFarmTaken) {
        farmSpawnPoint = gSpawnPointIndex;
        gSpawnPointIndex = FARM_SPAWN_POINT_11;
    }

}

RECOMP_HOOK_RETURN("setFarmVisitCutscenes")
void christmasInvited(void) {
    if (isFarmTaken) {
        gSpawnPointIndex = farmSpawnPoint;
        isFarmTaken = FALSE;
    }
}

static bool isMineClosed;
static u8 mineHour;

// nobody digs in the mine on the days of the Christmas game: they only do from 6:00
RECOMP_HOOK("setCaveCutscenes")
void christmasCloseMine(void) {
    isMineClosed = CHRISTMAS_DAYS;
    if (isMineClosed) {
        mineHour = gHour;
        gHour = 0;
    }
}

RECOMP_HOOK_RETURN("setCaveCutscenes")
void christmasClosedMine(void) {
    if (isMineClosed) {
        gHour = mineHour;
        isMineClosed = FALSE;
    }
}

/* ---- cutscenes: how they end --------------------------------------------- */

static u16 endedCutscene;       // 0 none of this mod
static bool isSceneChained;

RECOMP_HOOK("handleCutsceneCompletion")
void christmasSceneEnds(void) {

    endedCutscene = 0;

    if ((gCutsceneFlags & CUTSCENE_ACTIVE) && (gCutsceneCompletionFlags & CUTSCENE_COMPLETION_EXIT)
        && (gCutsceneBytecodeSegmentIndex == christmasCutscenes || gCutsceneBytecodeSegmentIndex == snowballCutscenes)) {
        endedCutscene = gCutsceneIndex;
        isSceneChained = (gCutsceneCompletionFlags & CUTSCENE_COMPLETION_CHAIN_NEXT) != 0;
    }

}

// from the black screen to the title. The end's texts are white: put the font back, as after the credits
static void endChristmasGame(void) {

    u32 start = (u32)&_fontPalette1SegmentRomStart;
    u32 end = (u32)&_fontPalette1SegmentRomEnd;

    nuPiReadRom(start, (u8*)FONT_PALETTE_1_BUFFER, end - start);
    setMessageBoxFont(0, 14, 14, (u8*)FONT_TEXTURE_BUFFER, (u16*)FONT_PALETTE_1_BUFFER);
    setMessageBoxInterpolationWithFlags(0, -4, 0);
    setMessageBoxSfx(MAIN_MESSAGE_BOX_INDEX, DIALOGUE_BEEP, MENU_OPEN_SFX, CLOSE);

    deactivateCutsceneExecutors();
    deactivateSprites();
    unloadMapAssets(MAIN_MAP_INDEX);
    initializeTitleScreen(0);

}

// The game has cleared up by now, but doesn't know what comes next
RECOMP_HOOK_RETURN("handleCutsceneCompletion")
void christmasNextScene(void) {

    u16 cutscene = endedCutscene;

    endedCutscene = 0;

    if (cutscene == 0) {
        return;
    }

    if (isSceneChained) {

        if (cutscene == CUTSCENE_CHRISTMAS_EVE) {
            prepareRink();
            changeScene(CUTSCENE_CHRISTMAS_SLEIGH, SQUARE_SPAWN_POINT_1);
        } else if (cutscene == CUTSCENE_SNOWBALL_INVITATION) {
            startSnowballFight();
        } else {
            return;
        }

        previousLightingRGBA.r = 0.0f;
        previousLightingRGBA.g = 0.0f;
        previousLightingRGBA.b = 0.0f;
        previousLightingRGBA.a = 0.0f;
        setMainLoopCallbackFunctionIndex(SET_AUDIO_AND_LIGHTING);
        gCutsceneCompletionFlags = 0;

        return;

    }

    switch (cutscene) {

        case CUTSCENE_CHRISTMAS_EVE:
        case CUTSCENE_CHRISTMAS_SLEIGH:
            setMainLoopCallbackFunctionIndex(END_OF_FESTIVAL_DAY_1);
            break;

        case CUTSCENE_SANTAS_VISIT:
            // back to where the night was interrupted. The clock has the new day already after a night awake
            setMainLoopCallbackFunctionIndex(checkLifeEventBit(STAYED_UP_FOR_SANTA) ? END_OF_DAY_2 : END_OF_DAY_1);
            break;

        case CUTSCENE_CHRISTMAS_END:
            endChristmasGame();
            break;

        case CUTSCENE_SNOWBALL_FIGHT:
            endSnowballFight();
            break;

    }

}

static bool endDayWithScene(void) {

    bool isEnd;

    if (!checkMapRGBADone(MAIN_MAP_INDEX) && (mainMap[MAIN_MAP_INDEX].mapState.flags & MAP_ACTIVE)) {
        return FALSE;
    }

    isEnd = !isSantaComing() && isChristmasOver();

    if (!isEnd && !isSantaComing()) {
        return FALSE;
    }

    clearHeldItemsAtEndOfDay();

    if (gPlayer.flags & PLAYER_RIDING_HORSE) {
        gPlayer.flags &= ~PLAYER_RIDING_HORSE;
        clearDailyEventBit(RIDING_HORSE);
        setHorseLocation(0xFF);
        horseInfo.flags &= ~HORSE_BEING_RODE;
    }

    setSpawnPoint(HOUSE_SPAWN_POINT_3);
    loadLevel(2);

    if (isEnd) {
        changeScene(CUTSCENE_CHRISTMAS_END, SANTA_VILLAGE_SPAWN_POINT_1);
    } else {
        startSantasVisit();
    }

    setMainLoopCallbackFunctionIndex(DREAM_CUTSCENES);

    return TRUE;

}

// in bed, and after a festival
static void christmasEndOfDay1(void) {
    if (!endDayWithScene()) {
        endOfDayCallback1();
    }
}

// up until 6:00
static void christmasEndOfDay2(void) {
    if (!endDayWithScene()) {
        endOfDayCallback2();
    }
}

/* ---- the main loop --------------------------------------------------------- */

// The snowball fight and the skating take the player's part out of the middle of it
RECOMP_PATCH void mainGameLoopCallback(void) {

    D_8018A062 = (s16)entities[ENTITY_PLAYER].coordinates.x;
    D_80237A20 = (s16)entities[ENTITY_PLAYER].coordinates.y;
    D_80182D8C = (s16)entities[ENTITY_PLAYER].coordinates.z;

    // the snowball fight moves everybody itself, and the clock waits for it
    if (!updateSnowballFight() && checkEntityMapSpaceDependent(ENTITY_PLAYER) && !checkEntityPaused(ENTITY_PLAYER)) {

        handleTimeUpdates();

        // on the ice the player glides instead of walking
        if (updateIceSkating()) {
            setNPCAnimations();
            updateAnimals();
        } else {
            updatePlayerAction();
            setNPCAnimations();
            updateAnimals();
            handlePlayerAnimation();
        }

        updateChristmas();

    }

    handleCutsceneCompletion();

}

/* ---- the player's buttons ------------------------------------------------ */

// Until the end of handlePlayerInput(), nothing is pressed: something of this mod has happened already

static bool isInputTaken;
static u32 takenButtons;
static u8 takenDirection;
static u8 takenMagnitude;

static void takeInput(void) {

    Controller* controller = &controllers[CONTROLLER_1];

    if (isInputTaken) {
        return;
    }

    isInputTaken = TRUE;
    takenButtons = controller->buttonPressed;
    takenDirection = controller->analogStick.direction;
    takenMagnitude = controller->analogStick.magnitude;

    controller->buttonPressed = 0;
    controller->analogStick.direction = 0xFF;
    controller->analogStick.magnitude = 0;

}

RECOMP_HOOK_RETURN("handlePlayerInput")
void christmasGiveInputBack(void) {

    Controller* controller = &controllers[CONTROLLER_1];

    if (isInputTaken) {
        isInputTaken = FALSE;
        controller->buttonPressed = takenButtons;
        controller->analogStick.direction = takenDirection;
        controller->analogStick.magnitude = takenMagnitude;
    }

}

static bool isLevelAsked;           // handleLevelInteraction() hasn't looked yet what is in front of the player
static bool isLevelAnswered;        // something in the level has reacted
static bool isHourChanged;

RECOMP_HOOK("handleLevelInteraction")
void christmasAskLevel(void) {
    isLevelAsked = TRUE;
    isLevelAnswered = FALSE;
}

// The game knows nothing to do with the numbers of Santa's maps. A new spawn point, a sound or an opening door
// it finds itself afterwards
RECOMP_HOOK_RETURN("getLevelInteractionIndexFromEntityPosition")
void christmasLevelInteraction(void) {

    u8 index = recomphook_get_return_u8();

    if (!isLevelAsked) {
        return;
    }

    isLevelAsked = FALSE;

    if (IS_SANTA_LEVEL(gBaseMapIndex) && index != 0 && handleSantaLevelInteractions(gBaseMapIndex, index, &levelInteractionsInfo)) {
        setPlayerAction(CONTROLLER_INPUT, ANIM_DEFAULT);
        isLevelAnswered = TRUE;
        takeInput();
    }

}

// the little hole
RECOMP_HOOK("handleHarvestSpriteCaveLevelInteractions")
void christmasHole(u16 mapIndex, u8 levelInteractionIndex) {

    if (levelInteractionIndex != 18 || !checkButtonPressed(CONTROLLER_1, BUTTON_A) || !SANTA_HOLE_IS_OPEN
        || checkDailyEventBit(DAY_CONSUMING_CUTSCENE) || checkDailyEventBit(FESTIVAL)) {
        return;
    }

    if (!showSantasHole()) {
        setSpawnPoint(SANTA_TUNNEL_SPAWN_POINT_1);
    }

    setPlayerAction(CONTROLLER_INPUT, ANIM_DEFAULT);
    isLevelAnswered = TRUE;
    takeInput();

}

// The church opens for the concert at 18:00, when the rink closes. In the game it does at 19:00, and that is
// the next thing it asks
RECOMP_HOOK_RETURN("getCantEnterTextIndex")
void christmasChurchDoor(void) {
    if (gSpawnPointIndex == CHURCH_SPAWN_POINT_1 && CHRISTMAS_EVE && gHour == 18 && !checkLifeEventBit(MARRIED)) {
        gHour = 19;
        isHourChanged = TRUE;
    }
}

RECOMP_HOOK_RETURN("handleLevelInteraction")
void christmasLevelAnswered(void) {

    if (recomphook_get_return_s32()) {
        isLevelAnswered = TRUE;
    }

    if (isHourChanged) {
        gHour = 18;
        isHourChanged = FALSE;
    }

    isLevelAsked = FALSE;

}

static bool hasVillagerSpoken;

static bool isSpokenTo(u8 npc) {

    Entity* entity = &entities[npcs[npc].entityIndex];

    return (npcs[npc].flags & NPC_ENTITY_LOADED) && entity->entityCollidedWithIndex == ENTITY_PLAYER && entity->buttonPressed == BUTTON_A;

}

// what they say about Christmas, but not if the player holds something out to them
RECOMP_HOOK("checkNPCInteraction")
void christmasVillagers(void) {

    u8 i;

    hasVillagerSpoken = FALSE;

    if (gPlayer.heldItem) {
        return;
    }

    for (i = 0; i < MAX_NPCS; i++) {
        if (isSpokenTo(i)) {
            hasVillagerSpoken = !(i == BABY && gBabyAge < 120) && sayChristmasLine(i);
            break;
        }
    }

    if (!hasVillagerSpoken) {
        return;
    }

    npcs[i].animationMode = NPC_ANIMATION_TALKING;

    // their usual words stay unsaid, and so do those of whoever stands beside them
    for (i = 0; i < MAX_NPCS; i++) {
        if (isSpokenTo(i)) {
            entities[npcs[i].entityIndex].buttonPressed = 0;
        }
    }

    takeInput();

}

RECOMP_HOOK_RETURN("checkNPCInteraction")
void christmasTalk(void) {
    if (!hasVillagerSpoken && !isLevelAnswered && recomphook_get_return_u8() == 0 && talkToChristmasPeople()) {
        takeInput();
    }
}

/* ---- start --------------------------------------------------------------- */

RECOMP_HOOK_RETURN("initializeAll")
void christmasAddEverything(void) {

    CHRISTMAS_TEXT_INDEX = ADD_TEXTS(christmas);
    SNOWBALL_TEXT_INDEX = ADD_TEXTS(snowball);
    DIALOGUE_SNOWBALL = ADD_DIALOGUES(snowball, SNOWBALL_TEXT_INDEX, SNOWBALL_TEXT_INDEX);

    ENTITY_ASSET_SANTA = ADD_ENTITY_ASSET(santa, 1, santaAnimationScripts);
    setEntityAssetSize(ENTITY_ASSET_SANTA, 15, 15, 12, 12);

    ENTITY_ASSET_SNOWBALL = ADD_ENTITY_ASSET(snowball, 1, snowballAnimationScripts);
    setEntityAssetSize(ENTITY_ASSET_SNOWBALL, 0, 0, 0, 0);

    // after everything that has a number
    christmasCutscenes = ADD_CUTSCENES(christmas, 0xC);
    snowballCutscenes = ADD_CUTSCENES(snowballFight, 4);

    addPlaces();

    // registerMainLoopCallback() leaves alone what is there
    mainLoopCallbacksTable[END_OF_DAY_1] = christmasEndOfDay1;
    mainLoopCallbacksTable[END_OF_DAY_2] = christmasEndOfDay2;

}

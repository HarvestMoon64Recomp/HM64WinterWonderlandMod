#include "modding.h"
#include "common.h"
#include "assetIndices/entities.h"
#include "assetIndices/maps.h"
#include "assetIndices/dialogues.h"
#include "game/level.h"
#include "game/game.h"
#include "system/math.h"
#include "game/player.h"
#include "system/controller.h"
#include "system/message.h"
#include "system/dialogue.h"
#include "mainLoop.h"
#include "game/cutscenes.h"
#include "system/entity.h"
#include "system/graphic.h"
#include "system/mapController.h"
#include "buffers/entityBuffers.h"
#include "mainproc.h"

#include "santa_data.inc"

#define SANTA_ASSET ENTITY_ASSET_EMPTY_NPC_SPRITE
// Farm spawn point 1
#define SANTA_X (-352.0f)
#define SANTA_Z (48.0f)
#define SANTA_RADIUS 64.0f
#define SANTA_RETURN_PLAYER_Z (SANTA_Z + 40.0f)
#define SANTA_IDLE 0
#define SANTA_WALK 8
#define NO_ENTITY 0xFFFF
#define SANTA_REWARD 500

// Hiding spotss coordinates. Chosen to only be outdoors.
static const struct { u8 map; f32 x, z; } santaHideouts[] = {
    { FARM, -512, -416 }, { FARM, -256, 448 },
    { ROAD, -64, 0 }, { ROAD, -32, 64 },
    { RANCH, 256, 128 }, { RANCH, -64, 128 },
    { BEACH, -96, 176 }, { BEACH, -224, -96 },
    { MOUNTAIN_1, 128, 128 }, { MOUNTAIN_1, 192, -64 },
    { MOUNTAIN_2, -224, 160 }, { MOUNTAIN_2, -64, -160 },
    { POND, -96, -32 }, { POND, -224, -96 },
    { VILLAGE_1, 352, 96 }, { VILLAGE_1, -224, 288 },
    { VILLAGE_2, -224, 32 }, { VILLAGE_2, 256, 0 },
    { SQUARE, -144, 256 }, { SQUARE, -192, -32 },
    { VINEYARD, 192, 192 }, { VINEYARD, -192, 64 },
};
#define HIDEOUT_COUNT (sizeof(santaHideouts) / sizeof(santaHideouts[0]))

typedef enum {
    SANTA_READY, SANTA_INVITATION, SANTA_HIDE_FADING, SANTA_HIDING,
    SANTA_RETURN_FADING, SANTA_REWARD_DIALOGUE
} SantaGameState;
static SantaGameState santaGame;
static u8 hideout, lastHideout = 0xFF;

static const u8 santaInvitationBytecode[] = {
    DIALOGUE_OPCODE_SHOW_TEXT, 0, 0,
    DIALOGUE_OPCODE_SHOW_SELECTION_MENU, 0, 0, 2,
    DIALOGUE_OPCODE_END_DIALOGUE
};
static const char* santaMessage;

static u8 santaTargetMap(void) {
    return santaGame == SANTA_HIDING ? santaHideouts[hideout].map : FARM;
}

static u16 santaEntity = NO_ENTITY;
static EntityAssetDescriptor savedAsset;
static u16 savedFlags, savedAssetIndex;
static u8 direction, ticks;
static bool walking;
static bool attemptedSpawn;
static u8 spawnCooldown;
static f32 previousX, previousZ;
static bool santaTalkPending, santaTextLoading;

static void copySpriteBytes(void* dst, const u8* src, u32 count) {
    u8* out = dst;
    for (u32 i = 0; i < count; i++) out[i] = src[i];
}

static u32 readBE32(const u8* data) {
    return ((u32)data[0] << 24) | ((u32)data[1] << 16) | ((u32)data[2] << 8) | data[3];
}

_Static_assert(sizeof(santaPalette) <= NPC_LARGE_SIZE_PALETTE, "Santa palette too large");
_Static_assert(sizeof(santaAnimations) <= NPC_LARGE_SIZE_ANIM, "Santa animations too large");
_Static_assert(sizeof(santaSpriteToPalette) <= NPC_LARGE_SIZE_TEX_LOOKUP, "Santa palette lookup too large");
_Static_assert((SANTA_TEXTURE_COUNT + 1) * 4 <= NPC_LARGE_SIZE_SPRITESHEET, "Santa texture lookup too large");


RECOMP_HOOK("updateSprites") void santaStageTexture(void) {
    if (santaEntity == NO_ENTITY) return;
    Entity* entity = &entities[santaEntity];
    SpriteObject* sprite = &globalSprites[entity->globalSpriteIndex];

    if (!(sprite->stateFlags & SPRITE_ANIMATION_HEADER_PROCESSED)) {
        u16 script = santaAnimationScripts[entity->animationIndices.animationIndex + entity->direction];
        if (!startSpriteAnimation(entity->globalSpriteIndex, script & 0x1FFF, 0xFE)) return;
        setSpriteFlip(entity->globalSpriteIndex, (script & 0x8000) != 0, FALSE);
    }
    const u8* metadata = (const u8*)sprite->bitmapMetadataPtr;
    u16 index = metadata[0] | ((u16)metadata[1] << 8);
    if (index >= SANTA_TEXTURE_COUNT) return;
    u32 start = readBE32(santaTextures + index * 4);
    u32 end = readBE32(santaTextures + (index + 1) * 4);
    if (end <= start || end > sizeof(santaTextures) || end - start > NPC_LARGE_SIZE_TEX) return;
    u8* dest = gGraphicsBufferIndex ? entity->vaddrTexture2 : entity->vaddrTexture1;
    copySpriteBytes(dest, santaTextures + start, end - start);
    entity->vaddrSpritesheetIndex[index] = (u32)dest - (u32)entity->vaddrSpritesheetIndex;
}

static void removeSanta(void) {
    if (santaEntity == NO_ENTITY) return;
    Entity* entity = &entities[santaEntity];
    if (entity->entityAssetIndex == SANTA_ASSET) {
        deactivateEntity(santaEntity);
        entity->flags = savedFlags;
        entity->entityAssetIndex = savedAssetIndex;
    }
    entityAssetDescriptors[SANTA_ASSET] = savedAsset;
    santaEntity = NO_ENTITY;
    santaTalkPending = FALSE;
    attemptedSpawn = FALSE;
}

RECOMP_HOOK("deactivateSprites") void santaMapUnload(void) {
    removeSanta();
    attemptedSpawn = FALSE;
    spawnCooldown = 0;
}
RECOMP_HOOK("deactivateNPCEntities") void santaNpcUnload(void) { removeSanta(); }
RECOMP_HOOK("setupActiveNPCs") void santaBeforeNpcSetup(void) { removeSanta(); }
RECOMP_HOOK("loadEntity") void santaBeforeEntityLoad(u16 index) {
    if (index == santaEntity) removeSanta();
}

static void santaMoveTo(f32 x, f32 z) {
    if (santaEntity == NO_ENTITY) return;
    setEntityMovementVector(santaEntity, 0, 0, 0, 0);
    setEntityCoordinates(santaEntity, x, getTerrainHeightAtPosition(MAIN_MAP_INDEX, x, z), z);
    previousX = x;
    previousZ = z;
    walking = FALSE;
    ticks = 30;
    direction = DIRECTION_S;
    setEntityDirection(santaEntity, convertWorldDirectionToScreenDirection(direction, MAIN_MAP_INDEX));
    setEntityDirectionalAnimation(santaEntity, SANTA_IDLE);
}

static void santaResetGame(void) {
    santaGame = SANTA_READY;
    lastHideout = 0xFF;
    santaTalkPending = FALSE;
}

RECOMP_HOOK_RETURN("initializeGameVariables") void santaNewGame(void) { santaResetGame(); }
RECOMP_HOOK_RETURN("loadGameFromSram") void santaLoadGame(void) { santaResetGame(); }

static bool santaSpotOccupied(u8 spot) {
    for (u16 i = 0; i < MAX_ENTITIES; i++) {
        if ((entities[i].flags & (ENTITY_ACTIVE | ENTITY_IS_CURRENTLY_ANIMATED)) !=
            (ENTITY_ACTIVE | ENTITY_IS_CURRENTLY_ANIMATED)) continue;
        f32 dx = entities[i].coordinates.x - santaHideouts[spot].x;
        f32 dz = entities[i].coordinates.z - santaHideouts[spot].z;
        if (dx * dx + dz * dz < 32.0f * 32.0f) return TRUE;
    }
    return FALSE;
}

static void santaSpawn(void) {
    if (gBaseMapIndex != santaTargetMap() || santaEntity != NO_ENTITY || attemptedSpawn ||
        (gCutsceneFlags & (CUTSCENE_ACTIVE | CUTSCENE_SUPPRESS_NPC_SETUP))) return;
    attemptedSpawn = TRUE;
    if (santaGame == SANTA_HIDING && santaSpotOccupied(hideout)) {
        for (u8 i = 0; i < HIDEOUT_COUNT; i++) {
            if (i != hideout && santaHideouts[i].map == gBaseMapIndex &&
                !santaSpotOccupied(i)) {
                hideout = i;
                lastHideout = i;
                break;
            }
        }
    }

    // Do not override if another entity already uses the blank asset.
    for (u16 i = 0; i < MAX_ENTITIES; i++) {
        if ((entities[i].flags & ENTITY_IS_CURRENTLY_ANIMATED) &&
            entities[i].entityAssetIndex == SANTA_ASSET) {
            return;
        }
    }

    for (int i = ENTITY_WIFE - 1; i > ENTITY_PHOTOGRAPHER; i--) {
        Entity* entity = &entities[i];

        if ((u32)entity->vaddrTexture1 != ENTITY_SLOT_30_TEXTURE_1 + (i - 30) * NPC_LARGE_SLOT_SIZE ||
            !(entity->flags & ENTITY_ACTIVE) ||
            (entity->flags & (ENTITY_IS_CURRENTLY_ANIMATED | ENTITY_LOAD_PENDING)) ||
            entity->globalSpriteIndex >= MAX_SPRITES ||
            (globalSprites[entity->globalSpriteIndex].stateFlags & SPRITE_ACTIVE)) continue;

        copySpriteBytes(entity->vaddrAnimationMetadata, santaAnimations, sizeof(santaAnimations));
        copySpriteBytes(entity->vaddrPalette, santaPalette, sizeof(santaPalette));
        copySpriteBytes(entity->vaddrTextureToPaletteLookup, santaSpriteToPalette, sizeof(santaSpriteToPalette));
        if (!setSpriteType2(entity->globalSpriteIndex, (u32*)entity->vaddrAnimationMetadata,
                entity->vaddrSpritesheetIndex, (u32*)entity->vaddrPalette,
                (u8*)entity->vaddrTextureToPaletteLookup)) {
            continue;
        }

        santaEntity = i;
        savedFlags = entity->flags;
        savedAssetIndex = entity->entityAssetIndex;
        savedAsset = entityAssetDescriptors[SANTA_ASSET];
        entityAssetDescriptors[SANTA_ASSET].animationScripts = santaAnimationScripts;
        entityAssetDescriptors[SANTA_ASSET].shadowSpriteIndex = 0xFF;
        entityAssetDescriptors[SANTA_ASSET].flags = ENTITY_ASSET_ACTIVE;
        entityAssetDescriptors[SANTA_ASSET].spriteWidth = 12;
        entityAssetDescriptors[SANTA_ASSET].spriteHeight = 12;
        entityAssetDescriptors[SANTA_ASSET].collisionBufferX = 15;
        entityAssetDescriptors[SANTA_ASSET].collisionBufferY = 15;
        entity->entityAssetIndex = SANTA_ASSET;
        entity->flags = ENTITY_ACTIVE | ENTITY_INITIALIZED;
        entity->transformExempt = TRUE;
        entity->animationIndices.nextAnimationIndex = 0xFFFF;
        entity->movementVector.x = entity->movementVector.y = entity->movementVector.z = 0.0f;
        entity->yOffset = 0;
        f32 spawnX = santaGame == SANTA_HIDING ? santaHideouts[hideout].x : SANTA_X;
        f32 spawnZ = santaGame == SANTA_HIDING ? santaHideouts[hideout].z : SANTA_Z;
        setEntityCoordinates(i, spawnX, getTerrainHeightAtPosition(MAIN_MAP_INDEX, spawnX, spawnZ), spawnZ);
        setBilinearFiltering(entity->globalSpriteIndex, TRUE);
        Vec4f color = globalSprites[entities[ENTITY_PLAYER].globalSpriteIndex].currentRGBA;
        setEntityColor(i, color.r, color.g, color.b, color.a);
        direction = DIRECTION_S;
        ticks = 30;
        walking = FALSE;
        previousX = spawnX;
        previousZ = spawnZ;
        setEntityDirection(i, convertWorldDirectionToScreenDirection(direction, MAIN_MAP_INDEX));
        setEntityDirectionalAnimation(i, SANTA_IDLE);
        return;
    }
}

static void santaPositionReturningPlayer(void) {
    f32 x = SANTA_X;
    f32 z = SANTA_RETURN_PLAYER_Z;
    f32 y = getTerrainHeightAtPosition(MAIN_MAP_INDEX, x, z);
    gPlayer.coordinates.x = x;
    gPlayer.coordinates.y = y;
    gPlayer.coordinates.z = z;
    gPlayer.direction = DIRECTION_N;
    setEntityCoordinates(ENTITY_PLAYER, x, y, z);
    setEntityMovementVector(ENTITY_PLAYER, 0, 0, 0, 0);
    setEntityDirection(ENTITY_PLAYER, convertWorldDirectionToScreenDirection(DIRECTION_N, MAIN_MAP_INDEX));
    if (santaEntity != NO_ENTITY) {
        setEntityDirection(santaEntity, convertWorldDirectionToScreenDirection(DIRECTION_S, MAIN_MAP_INDEX));
    }
}

RECOMP_HOOK_RETURN("setupPlayerEntity") void santaReturnSpawn(void) {
    if (santaGame == SANTA_RETURN_FADING && gBaseMapIndex == FARM) {
        santaPositionReturningPlayer();
    }
}

// Retry loading when normal gameplay resumes.
RECOMP_HOOK_RETURN("loadLevel") void santaAfterLevelLoad(void) {
    santaSpawn();
}

RECOMP_HOOK("mainGameLoopCallback") void santaRetrySpawn(void) {
    if (santaEntity == NO_ENTITY && gBaseMapIndex == santaTargetMap()) {
        if (spawnCooldown) --spawnCooldown;
        else {
            spawnCooldown = 30;
            attemptedSpawn = FALSE;
            santaSpawn();
        }
    }
}

static void santaShowText(const char* message) {
    santaMessage = message;
    santaTextLoading = TRUE;
    showTextBox(1, LEVEL_INTERACTIONS_TEXT_INDEX, 0, 0, 2);
    santaTextLoading = FALSE;
}

static void santaChooseHideout(void) {
    u8 available[HIDEOUT_COUNT];
    u8 count = 0;
    for (u8 i = 0; i < HIDEOUT_COUNT; i++) {
        if (i != lastHideout) available[count++] = i;
    }
    hideout = available[getRandomNumberInRange(0, count - 1)];
    lastHideout = hideout;
    santaGame = SANTA_HIDING;
    if (gBaseMapIndex == santaTargetMap()) {
        santaMoveTo(santaHideouts[hideout].x, santaHideouts[hideout].z);
    } else {
        removeSanta();
    }
}
// Fading
RECOMP_HOOK_RETURN("exitLevelCallback") void santaAfterFade(void) {
    if (santaGame == SANTA_HIDE_FADING &&
        mainLoopCallbackCurrentIndex == SET_AUDIO_AND_LIGHTING) {
        santaChooseHideout();

        setEntityMapSpaceIndependent(ENTITY_PLAYER, TRUE);
    }
}

static u32 santaSavedRepeat;
static bool santaMenuInputActive;
RECOMP_HOOK("handleMenuNavigation") void santaMenuInput(u16 index) {
    if (santaGame != SANTA_INVITATION || index != 0) return;
    santaMenuInputActive = TRUE;
    santaSavedRepeat = controllers[CONTROLLER_1].buttonRepeat;
    u32 buttons = santaSavedRepeat | controllers[CONTROLLER_1].buttonPressed;
    if (buttons & BUTTON_D_UP) controllers[CONTROLLER_1].buttonRepeat |= BUTTON_STICK_NORTHEAST;
    if (buttons & BUTTON_D_DOWN) controllers[CONTROLLER_1].buttonRepeat |= BUTTON_STICK_SOUTHWEST;
}
RECOMP_HOOK_RETURN("handleMenuNavigation") void santaMenuInputRestore(void) {
    if (!santaMenuInputActive) return;
    controllers[CONTROLLER_1].buttonRepeat = santaSavedRepeat;
    santaMenuInputActive = FALSE;
}

RECOMP_HOOK_RETURN("handleDialogueCallback") void santaFinishInvitation(void) {
    if (santaGame != SANTA_INVITATION || mainLoopCallbackCurrentIndex != MAIN_GAME) return;
    if (getSelectedMenuRow(0) == 0) {
        santaGame = SANTA_HIDE_FADING;
        handleExitLevel(0, SET_AUDIO_AND_LIGHTING);
    } else {
        santaGame = SANTA_READY;
    }
}

RECOMP_HOOK_RETURN("messageBoxCallback") void santaFinishDialogue(void) {
    if (mainLoopCallbackCurrentIndex == MAIN_GAME && santaGame == SANTA_REWARD_DIALOGUE)
        santaGame = SANTA_READY;
}

RECOMP_HOOK("mainGameLoopCallback") void santaGiveReward(void) {
    if (santaGame != SANTA_RETURN_FADING || gBaseMapIndex != FARM ||
        santaEntity == NO_ENTITY || mainLoopCallbackCurrentIndex != MAIN_GAME ||
        (gCutsceneFlags & CUTSCENE_ACTIVE)) return;
    santaPositionReturningPlayer();
    u32 reward = gGold < MAX_GOLD ? MAX_GOLD - gGold : 0;
    if (reward > SANTA_REWARD) reward = SANTA_REWARD;
    gGold += reward;
    santaGame = SANTA_REWARD_DIALOGUE;
    if (reward == SANTA_REWARD) santaShowText("You found me!\n500 G for you!");
    else if (reward) santaShowText("You found me!\nHappy holidays!");
    else santaShowText("You found me!\nYour purse is full!");
}

// Use normal entity physics and stuff.
RECOMP_HOOK("updateEntities") void santaWalk(void) {
    if (santaEntity == NO_ENTITY) return;
    Entity* entity = &entities[santaEntity];
    if ((gBaseMapIndex != santaTargetMap() && santaGame != SANTA_RETURN_FADING) || entity->entityAssetIndex != SANTA_ASSET ||
        !(entity->flags & ENTITY_IS_CURRENTLY_ANIMATED)) {
        removeSanta();
        return;
    }
    // Match the player's sprite lighting.
    Vec4f rgba = globalSprites[entities[ENTITY_PLAYER].globalSpriteIndex].currentRGBA;
    setEntityColor(santaEntity, rgba.r, rgba.g, rgba.b, rgba.a);
    if (entity->flags & ENTITY_PAUSED) return;
    setEntityMovementVector(santaEntity, 0, 0, 0, 0);

    // Stay still at the hiding spot (and while speaking).
    if (santaGame != SANTA_READY) return;

    // Patrolling
    if (walking && entity->coordinates.x == previousX && entity->coordinates.z == previousZ) ticks = 0;
    if (!ticks) {
        walking = !walking;
        if (walking) {
            direction = (direction + 2) % 8;
            ticks = 80;
        } else {
            ticks = 20;
        }
        setEntityDirectionalAnimation(santaEntity, walking ? SANTA_WALK : SANTA_IDLE);
    }
    ticks--;
    setEntityDirection(santaEntity, convertWorldDirectionToScreenDirection(direction, MAIN_MAP_INDEX));
    previousX = entity->coordinates.x;
    previousZ = entity->coordinates.z;
    if (walking) {
        Vec3f movement = getMovementVectorFromDirection(1.0f, direction, 0.0f);
        f32 x = previousX + movement.x;
        f32 z = previousZ + movement.z;
        if (x < SANTA_X - SANTA_RADIUS || x > SANTA_X + SANTA_RADIUS ||
            z < SANTA_Z - SANTA_RADIUS || z > SANTA_Z + SANTA_RADIUS) {
            ticks = 0;
        } else {
            setEntityMovementVector(santaEntity, movement.x, 0.0f, movement.z, 1.0f);
        }
    }
}

RECOMP_HOOK("handlePlayerInput") void santaCheckTalk(void) {
    santaTalkPending = FALSE;
    if (santaEntity == NO_ENTITY || gBaseMapIndex != santaTargetMap() ||
        (santaGame != SANTA_READY && santaGame != SANTA_HIDING) ||
        mainLoopCallbackCurrentIndex != MAIN_GAME || gPlayer.heldItem ||
        (gPlayer.flags & PLAYER_RIDING_HORSE) ||
        (gCutsceneFlags & CUTSCENE_ACTIVE) ||
        !checkButtonPressed(CONTROLLER_1, BUTTON_A)) return;
    checkEntityProximity(ENTITY_PLAYER, 0.0f, 8.0f, BUTTON_A);
    Entity* santa = &entities[santaEntity];
    if (santa->entityCollidedWithIndex != ENTITY_PLAYER || santa->buttonPressed != BUTTON_A) return;
    santaTalkPending = TRUE;
    controllers[CONTROLLER_1].buttonPressed = 0;
    controllers[CONTROLLER_1].button &= ~BUTTON_A;
}

// Encode the dialogue into the buffer format.
RECOMP_HOOK("countTextLines") void santaWriteGreeting(u16 index, u16 textIndex) {
    const char* text = NULL;
    if (santaGame == SANTA_INVITATION && mainLoopCallbackCurrentIndex == DIALOGUE) {
        if (index == dialogues[0].sessionManager.mainMessageBoxIndex)
            text = "Do you want to\nplay hide & seek?\nHo ho ho!";
        else if (index == dialogues[0].sessionManager.overlayMessageBoxIndex)
            text = "Yes\nNo";
    } else if (santaTextLoading && index == MAIN_MESSAGE_BOX_INDEX) {
        text = santaMessage;
    }
    if (!text) return;
    u8* output = messageBoxes[index].textBufferBase;
    u32 pos = 0;
    for (u32 i = 0;; i++) {
        if ((i & 7) == 0) output[pos++] = 0; // every glyph is one byte
        char c = text[i];
        u8 code;
        if (c >= 'A' && c <= 'Z') code = char_A + c - 'A' + 0xB;
        else if (c >= 'a' && c <= 'z') code = char_a + c - 'a' + 0xB;
        else if (c >= '1' && c <= '9') code = char_1 + c - '1' + 0xB;
        else if (c == '0') code = char_0 + 0xB;
        else if (c == ' ') code = char_SPACE + 0xB;
        else if (c == '!') code = char_EXCLAMATION_MARK + 0xB;
        else if (c == '?') code = char_QUESTION_MARK + 0xB;
        else if (c == '&') code = char_AMPERSAND + 0xB;
        else if (c == '\n') code = CHARACTER_CONTROL_LINEBREAK;
        else code = CHARACTER_CONTROL_TEXT_END;
        output[pos++] = code;
        if (!c) break;
    }
}

RECOMP_HOOK_RETURN("handlePlayerInput") void santaStartTalk(void) {
    if (!santaTalkPending) return;
    santaTalkPending = FALSE;
    if (santaEntity == NO_ENTITY || mainLoopCallbackCurrentIndex != MAIN_GAME ||
        gPlayer.actionHandler != CONTROLLER_INPUT) return;
    direction = (convertScreenDirectionToWorldDirection(entities[ENTITY_PLAYER].direction, MAIN_MAP_INDEX) + 4) % 8;
    walking = FALSE;
    ticks = 30;
    setEntityMovementVector(santaEntity, 0, 0, 0, 0);
    setEntityDirection(santaEntity, convertWorldDirectionToScreenDirection(direction, MAIN_MAP_INDEX));
    setEntityDirectionalAnimation(santaEntity, SANTA_IDLE);
    if (santaGame == SANTA_READY) {
        santaGame = SANTA_INVITATION;
        showMessageBox(1, DIALOGUE_DIARY, 0, 0, 2);
        dialogues[0].dialogueBytecodePointer = (void*)santaInvitationBytecode;
    } else if (santaGame == SANTA_HIDING) {
        santaGame = SANTA_RETURN_FADING;
        setSpawnPoint(FARM_SPAWN_POINT_1);
        handleExitLevel(0, MAP_LOAD);
    }
}

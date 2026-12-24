#ifndef _RECOMP_MOD_ASSETS_H_
#define _RECOMP_MOD_ASSETS_H_

#include "common.h"

// Texts, dialogues, sprites, maps and cutscenes that come with the mod: tools/make_assets.py makes them.
// They have the symbols a ROM build would have:
// _tvShowsTextSegmentRomStart and so on. Include ld_symbols.h for them.
//
// Those are addresses for nuPiReadRom(), like the originals: hand them to the game, don't read from them.
//
// The number of a new bank or sprite is only known when the game runs, so that mods don't have to agree
// on numbers. Get it once, in a return hook on initializeAll(), and keep it in a variable.

// a bank of texts, for initializeMessageBox() and showTextBox()
#define ADD_TEXTS(name) \
    addTextBank((u32)&_##name##TextIndexSegmentRomStart, (u32)&_##name##TextIndexSegmentRomEnd, (u32)&_##name##TextSegmentRomStart)

// a bank of dialogues, for initializeDialogueSession() and npcToDialogueBytecodeIndex[]
#define ADD_DIALOGUES(name, textBank, menuTextBank) \
    addDialogueBank(textBank, menuTextBank, (u32)&_##name##DialogueIndexSegmentRomStart, (u32)&_##name##DialogueIndexSegmentRomEnd, (u32)&_##name##DialogueSegmentRomStart)

// a character or item, for loadEntity() and npcToEntityAssetIndex[]. For sprites of type 1.
#define ADD_ENTITY_ASSET(name, shadowSpriteIndex, animationScripts) \
    addEntityAsset((u32)&_##name##TextureSegmentRomStart, (u32)&_##name##TextureSegmentRomEnd, (u32)&_##name##AssetsIndexSegmentRomStart, (u32)&_##name##AssetsIndexSegmentRomEnd, (u32)&_##name##SpritesheetIndexSegmentRomStart, (u32)&_##name##SpritesheetIndexSegmentRomEnd, shadowSpriteIndex, animationScripts)

// a map in the place of one of the game's, or with one of the free numbers 92 to 95
#define SET_MAP(mapIndex, name) \
    setMapData(mapIndex, (u32)&_##name##SegmentRomStart, (u32)&_##name##SegmentRomEnd)

// a bank of cutscenes, for initializeCutscene(). After everything whose number the cutscenes use, because
// it writes those into them. entry is where they start: 4 for each word of .local, and 0 without any
#define ADD_CUTSCENES(name, entry) \
    addCutsceneBank((u32)&_##name##SegmentRomStart, (u32)&_##name##SegmentRomEnd, entry)

// from nuPiReadRom()'s address to the real one: the opposite of the offset in src/christmas/assets.s
#ifndef MOD_ROM_TO_MEMORY
#define MOD_ROM_TO_MEMORY 0x41000000
#endif

// An asset of the mod's own in memory, to change it before the game reads it
#define MOD_ASSET_DATA(name) ((u8*)((u32)&_##name##SegmentRomStart + MOD_ROM_TO_MEMORY))

// Reads from the player's ROM: up to 32 KB, from any address to any address. For what has to be made of
// the game's art when the game starts. Plain copies of it are left out of the mod already.
extern void readRom(u32 romAddress, void* buffer, u32 size);

// All return the new number, or 0 when there is no room left
extern u16 addTextBank(u32 romIndexStart, u32 romIndexEnd, u32 romTextStart);
extern u16 addDialogueBank(u16 textBank, u16 menuTextBank, u32 romIndexStart, u32 romIndexEnd, u32 romStart);
extern u16 addCutsceneBank(u32 romStart, u32 romEnd, u32 entry);
extern u16 addEntityAsset(u32 romTextureStart, u32 romTextureEnd, u32 romAssetsIndexStart, u32 romAssetsIndexEnd, u32 romSpritesheetIndexStart, u32 romSpritesheetIndexEnd, u8 shadowSpriteIndex, u16* animationScripts);

// As setEntityCollisionBuffers() and setEntitySpriteDimensions(), which refuse new numbers
extern void setEntityAssetSize(u16 entityAssetIndex, u8 collisionX, u8 collisionY, u16 width, u16 height);

extern void setMapData(u16 mapIndex, u32 romStart, u32 romEnd);

#endif

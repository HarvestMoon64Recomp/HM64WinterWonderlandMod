#include "modding.h"
#include "common.h"

#include "modAssets.h"

#include "system/dialogue.h"
#include "system/entity.h"
#include "system/mapController.h"
#include "system/globalSprites.h"
#include "system/message.h"

#include "game/cutscenes.h"

#include "buffers/buffers.h"

extern void* memcpy(void* destination, const void* source, size_t size);
extern MapDataAddress mapDataAddresses[MAX_MAP_ADDRESSES];
extern u8* characterAvatarsAnimationsPtr;

#define MOD_ROM_TOP 0x40

static u32 readAddress;
static void* readBuffer;
static u32 readSize;

RECOMP_HOOK("nuPiReadRom")
void modAssetsBeforeRead(u32 romAddress, void* buffer, u32 size) {
    readAddress = romAddress;
    readBuffer = buffer;
    readSize = size;
}

RECOMP_HOOK_RETURN("nuPiReadRom")
void modAssetsAfterRead(void) {
    if (readAddress >> 24 == MOD_ROM_TOP) {
        memcpy(readBuffer, (void*)(readAddress + MOD_ROM_TO_MEMORY), readSize);
    }
}

static bool canBeRead(u32 romEnd) {

    if (romEnd > (u32)(MOD_ROM_TOP + 1) << 24) {
        return FALSE;
    }

    return TRUE;

}

typedef struct {
    u32 rom;
    u8* to;
    u32 size;               // 0 after the last one
    const u8* lookup;       // what each byte becomes, or NULL. For a picture with other colour numbers
} RomCopy;

typedef struct {
    const u8* from;
    u8* to;
    u32 size;
} OwnPart;

extern const RomCopy modRomCopies[];
extern const OwnPart modOwnParts[];

#define ROM_PIECE 0x8000
#define ROM_SIZE 0x1000000

static u8 romPiece[ROM_PIECE] __attribute__((aligned(16)));

RECOMP_HOOK("initializeAll")
void modAssetsBuild(void) {

    const RomCopy* copy;
    const OwnPart* part;
    const u8* from;
    u32 start = 0;
    u32 end = 0;
    u32 i;

    for (copy = modRomCopies; copy->size != 0; copy++) {

        if (copy->rom < start || copy->rom + copy->size > end) {
            start = copy->rom & ~0xF;
            end = start + ROM_PIECE;
            if (end > ROM_SIZE) {
                end = ROM_SIZE;
            }
            nuPiReadRom(start, romPiece, end - start);
        }

        from = romPiece + (copy->rom - start);

        if (copy->lookup == NULL) {
            memcpy(copy->to, from, copy->size);
        } else {
            for (i = 0; i < copy->size; i++) {
                copy->to[i] = copy->lookup[from[i]];
            }
        }

    }

    for (part = modOwnParts; part->size != 0; part++) {
        memcpy(part->to, part->from, part->size);
    }

}

void readRom(u32 romAddress, void* buffer, u32 size) {

    // the recomp only reads from even addresses
    u32 start = romAddress & ~0xF;

    if (romAddress - start + size > ROM_PIECE) {
        return;
    }

    nuPiReadRom(start, romPiece, (romAddress - start + size + 0xF) & ~0xF);
    memcpy(buffer, romPiece + (romAddress - start), size);

}

#define FIRST_TEXT_BANK 46211       // 0x80237A30
#define LAST_TEXT_BANK 46274
#define FIRST_DIALOGUE_BANK 8606    // 0x80237E30
#define LAST_DIALOGUE_BANK 8637
#define FIRST_ENTITY_ASSET 22914    // 0x80238140
#define LAST_ENTITY_ASSET 22956     // ends at 0x802387F8

_Static_assert(sizeof(TextAddresses) == 16, "FIRST_TEXT_BANK is wrong");
_Static_assert(sizeof(DialogueBytecodeAddressInfo) == 24, "FIRST_DIALOGUE_BANK is wrong");
_Static_assert(sizeof(EntityAssetDescriptor) == 40, "FIRST_ENTITY_ASSET is wrong");

static bool isOwnTextBank(u16 bank);
static void rememberTextBank(u16 bank);

u16 addTextBank(u32 romIndexStart, u32 romIndexEnd, u32 romTextStart) {

    TextAddresses* table = textAddresses;
    u16 i;

    if (!canBeRead(romIndexEnd) || !canBeRead(romTextStart)) {
        return 0;
    }

    for (i = FIRST_TEXT_BANK; i <= LAST_TEXT_BANK; i++) {
        if (table[i].romIndexStart == 0) {
            table[i].romIndexStart = romIndexStart;
            table[i].romIndexEnd = romIndexEnd;
            table[i].indexVaddr = (u32*)TEXT_ADDRESSES_INDEX_BUFFER;
            table[i].romTextStart = romTextStart;
            rememberTextBank(i);
            return i;
        }
    }

    // no room left
    return 0;

}

u16 addDialogueBank(u16 textBank, u16 menuTextBank, u32 romIndexStart, u32 romIndexEnd, u32 romStart) {

    DialogueBytecodeAddressInfo* table = dialogueBytecodeAddresses;
    u16 i;

    if (!canBeRead(romIndexEnd) || !canBeRead(romStart)) {
        return 0;
    }

    for (i = FIRST_DIALOGUE_BANK; i <= LAST_DIALOGUE_BANK; i++) {
        if (table[i].romIndexStart == 0) {
            table[i].romIndexStart = romIndexStart;
            table[i].romIndexEnd = romIndexEnd;
            table[i].vaddrIndex = (u32*)DIALOGUE_BYTECODE_INDEX_BUFFER;
            table[i].romStart = (u32*)romStart;
            table[i].vaddr = (u32*)DIALOGUE_BYTECODE_BUFFER;
            table[i].textAddressesIndex = textBank;
            table[i].selectionMenuTextAddressesIndex = menuTextBank;
            return i;
        }
    }

    // no room left
    return 0;

}

u16 addEntityAsset(u32 romTextureStart, u32 romTextureEnd, u32 romAssetsIndexStart, u32 romAssetsIndexEnd, u32 romSpritesheetIndexStart, u32 romSpritesheetIndexEnd, u8 shadowSpriteIndex, u16* animationScripts) {

    EntityAssetDescriptor* table = entityAssetDescriptors;
    u16 i;

    if (!canBeRead(romTextureEnd) || !canBeRead(romAssetsIndexEnd) || !canBeRead(romSpritesheetIndexEnd)) {
        return 0;
    }

    for (i = FIRST_ENTITY_ASSET; i <= LAST_ENTITY_ASSET; i++) {
        if (table[i].flags == 0) {
            table[i].romTextureStart = (void*)romTextureStart;
            table[i].romTextureEnd = (void*)romTextureEnd;
            table[i].romAssetsIndexStart = (void*)romAssetsIndexStart;
            table[i].romAssetsIndexEnd = (void*)romAssetsIndexEnd;
            table[i].romSpritesheetIndexStart = (void*)romSpritesheetIndexStart;
            table[i].romSpritesheetIndexEnd = (void*)romSpritesheetIndexEnd;
            table[i].shadowSpriteIndex = shadowSpriteIndex;
            table[i].animationScripts = animationScripts;
            table[i].flags = ENTITY_ASSET_ACTIVE | ENTITY_ASSET_IS_TYPE_1_SPRITE;
            return i;
        }
    }

    // no room left
    return 0;

}

void setEntityAssetSize(u16 entityAssetIndex, u8 collisionX, u8 collisionY, u16 width, u16 height) {

    EntityAssetDescriptor* table = entityAssetDescriptors;

    table[entityAssetIndex].collisionBufferX = collisionX;
    table[entityAssetIndex].collisionBufferY = collisionY;
    table[entityAssetIndex].spriteWidth = width;
    table[entityAssetIndex].spriteHeight = height;

}

#define ENHANCED_MAP_CACHED 0x20     // MAP_CONTROLLER_DATA_CACHED there. The game itself doesn't use it

void setMapData(u16 mapIndex, u32 romStart, u32 romEnd) {

    if (mapIndex >= MAX_MAP_ADDRESSES || !canBeRead(romEnd)) {
        return;
    }

    mapDataAddresses[mapIndex].romStart = (void*)romStart;
    mapDataAddresses[mapIndex].romEnd = (void*)romEnd;
    mapDataAddresses[mapIndex].flags = MAP_DATA_ADDRESS_ACTIVE;

    // Harvest Moon 64 Enhanced keeps the last map in memory and only goes by its number
    mapControllers[MAIN_MAP_INDEX].flags &= ~ENHANCED_MAP_CACHED;

}

// ---- Cutscenes ----

#define FIRST_CUTSCENE_BANK 36
#define LAST_CUTSCENE_BANK 47

typedef struct {
    u32 romStart;
    u32 romEnd;
} CutsceneBank;

extern CutsceneBank cutsceneBytecodeAddresses[];
extern u32 cutsceneEntryPointAddresses[];
extern u32 cutsceneBankLoadAddresses[];
extern u16 cutsceneExecutorIndices[];

typedef struct {
    u16* place;             // NULL after the last one
    const u16* number;
} ModNumber;

extern const ModNumber modNumbers[];

u16 addCutsceneBank(u32 romStart, u32 romEnd, u32 entry) {

    const ModNumber* number;
    u16 i;

    if (!canBeRead(romEnd)) {
        return 0;
    }

    for (number = modNumbers; number->place != NULL; number++) {
        *number->place = *number->number;
    }

    for (i = FIRST_CUTSCENE_BANK; i <= LAST_CUTSCENE_BANK; i++) {
        if (cutsceneBytecodeAddresses[i].romStart == 0) {
            cutsceneBytecodeAddresses[i].romStart = romStart;
            cutsceneBytecodeAddresses[i].romEnd = romEnd;
            cutsceneEntryPointAddresses[i] = CUTSCENE_BYTECODE_BUFFER_2 + entry;
            cutsceneBankLoadAddresses[i] = CUTSCENE_BYTECODE_BUFFER_2;
            cutsceneExecutorIndices[i] = 0;
            return i;
        }
    }

    // no room left
    return 0;

}

// ---- The texts of a message box ----

typedef struct {
    u16 bank;
    u16 number;
    const u8* text;         // NULL after the last one
    u32 size;
} GameText;

typedef struct {
    u32 romTextureStart;
    u32 romTextureEnd;
    u32 romAssetsIndexStart;
    u32 romAssetsIndexEnd;
    u32 romSpritesheetIndexStart;
    u32 romSpritesheetIndexEnd;
    u16 first;              // [CHARACTER_AVATAR:...] in the mod's texts
    u16 count;              // 0 after the last one
} Portraits;

extern const GameText modGameTexts[];
extern const Portraits modPortraits[];

#define GAME_PORTRAITS 143
#define TEXT_BANKS_MAX 8

static u16 ownTextBanks[TEXT_BANKS_MAX];
static u8 ownTextBankCount;

static u8 portraitAnimations[256];
static CharacterAvatar gamePortraits;
static bool havePortraits;
static const Portraits* loadedPortraits;        // NULL: the game's

static void rememberTextBank(u16 bank) {
    if (ownTextBankCount < TEXT_BANKS_MAX) {
        ownTextBanks[ownTextBankCount++] = bank;
    }
}

static bool isOwnTextBank(u16 bank) {

    u8 i;

    for (i = 0; i < ownTextBankCount; i++) {
        if (ownTextBanks[i] == bank) {
            return TRUE;
        }
    }

    return FALSE;

}

static const Portraits* findPortraits(const u8* text) {

    const Portraits* portraits;

    // the first byte says which of the next eight characters are long ones
    if ((text[0] & 0x80) || text[1] != CHARACTER_CONTROL_CHARACTER_AVATAR) {
        return NULL;
    }

    for (portraits = modPortraits; portraits->count != 0; portraits++) {
        if (portraits->first <= text[2] && text[2] < portraits->first + portraits->count) {
            return portraits;
        }
    }

    return NULL;

}

static void usePortraits(const Portraits* portraits) {

    CharacterAvatar* avatar = &characterAvatars[0];
    u16 i;

    // the game keeps the sprite from the text before, if it is still there
    if (portraits != loadedPortraits) {
        deactivateSprite(avatar->spriteIndex);
        loadedPortraits = portraits;
    }

    if (portraits == NULL) {
        return;
    }

    if (characterAvatarsAnimationsPtr != portraitAnimations) {
        memcpy(portraitAnimations, characterAvatarsAnimationsPtr, GAME_PORTRAITS);
        characterAvatarsAnimationsPtr = portraitAnimations;
    }
    for (i = 0; i < portraits->count; i++) {
        portraitAnimations[portraits->first + i] = i;
    }

    gamePortraits = *avatar;
    havePortraits = TRUE;

    avatar->romTextureStart = portraits->romTextureStart;
    avatar->romTextureEnd = portraits->romTextureEnd;
    avatar->romAssetsIndexStart = portraits->romAssetsIndexStart;
    avatar->romAssetsIndexEnd = portraits->romAssetsIndexEnd;
    avatar->romSpritesheetIndexStart = portraits->romSpritesheetIndexStart;
    avatar->romSpritesheetIndexEnd = portraits->romSpritesheetIndexEnd;

}

RECOMP_HOOK("countTextLines")
void modAssetsChangeText(u16 messageBoxIndex, u16 textIndex) {

    const GameText* text;
    MessageBox* messageBox = &messageBoxes[messageBoxIndex];

    for (text = modGameTexts; text->text != NULL; text++) {
        if (text->bank == messageBox->textAddressesIndex && text->number == textIndex) {
            memcpy(messageBox->textBufferBase, text->text, text->size);
        }
    }

    if (messageBox->flags & MESSAGE_BOX_HAS_CHARACTER_AVATAR) {
        usePortraits(isOwnTextBank(messageBox->textAddressesIndex) ? findPortraits(messageBox->textBufferBase) : NULL);
    }

}

RECOMP_HOOK_RETURN("initializeMessageBox")
void modAssetsRestorePortraits(void) {
    if (havePortraits) {
        characterAvatars[0] = gamePortraits;
        havePortraits = FALSE;
    }
}

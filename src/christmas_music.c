#include "modding.h"
#include "common.h"

#include "modAssets.h"

#include "system/audio.h"

#include "assetIndices/sequences.h"

extern Addresses sequenceRomAddresses[TOTAL_SEQUENCES];

extern u8 winterWonderlandSequence[];
extern u8 winterWonderlandSequenceEnd[];

#define BELLS_SIZE 0x180
#define BELLS_START 0xE2
#define BELLS_END 0x172

// commands of the music player
#define SEQUENCE_FOR 0x95
#define SEQUENCE_NEXT 0x96
#define SEQUENCE_STOP 0x80

static u8 titleBells[BELLS_SIZE] __attribute__((aligned(16)));

static void addTitleBells(void) {

    u32 rom = sequenceRomAddresses[SLEIGH_BELLS].romAddrStart;

    readRom(rom, titleBells, BELLS_START);
    readRom(rom + BELLS_START, titleBells + BELLS_START + 2, BELLS_END - BELLS_START);

    titleBells[BELLS_START] = SEQUENCE_FOR;
    titleBells[BELLS_START + 1] = 0xFF;
    titleBells[BELLS_END + 2] = SEQUENCE_NEXT;
    titleBells[BELLS_END + 3] = SEQUENCE_STOP;

    sequenceRomAddresses[TITLE_THEME].romAddrStart = (u32)titleBells - MOD_ROM_TO_MEMORY;
    sequenceRomAddresses[TITLE_THEME].romAddrEnd = (u32)titleBells + BELLS_SIZE - MOD_ROM_TO_MEMORY;

}

RECOMP_HOOK_RETURN("initializeAll")
void winterWonderlandAddMusic(void) {
    sequenceRomAddresses[WINTER_THEME].romAddrStart = (u32)winterWonderlandSequence - MOD_ROM_TO_MEMORY;
    sequenceRomAddresses[WINTER_THEME].romAddrEnd = (u32)winterWonderlandSequenceEnd - MOD_ROM_TO_MEMORY;
    addTitleBells();
}

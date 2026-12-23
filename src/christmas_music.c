#include "modding.h"
#include "common.h"
#include "nualstl_n.h"
#include "assetIndices/sequences.h"
#include "game/gameAudio.h"
#include "game/level.h"
#include "game/gameStatus.h"
#include "game/cutscenes.h"
#include "game/cutsceneCompletionFlags.h"
#include "mainLoop.h"
#include "system/mapController.h"

#include "christmas_music.inc"

extern Addresses sequenceRomAddresses[TOTAL_SEQUENCES];
static bool stageChristmasMusic;

static bool isBackgroundMusic(u32 address) {
    static const u8 indices[] = {
        TITLE_THEME, SPORTS_FESTIVAL, SPRING_THEME, SUMMER_THEME,
        AUTUMN_THEME, WINTER_THEME, NAMING_SCREEN_THEME, FESTIVAL_THEME,
        SPORTS_FESTIVAL_THEME_2, SPIRIT_FESTIVAL_THEME, DOG_RACE_THEME,
        RACING_FESTIVAL_THEME, FESTIVAL_DANCE_THEME, MOUNTAIN_THEME,
        VILLAGE_THEME, POND_THEME, CHURCH_THEME, TAVERN_THEME,
        TYPHOON_AMBIENCE_1, TYPHOON_AMBIENCE_2, NIGHT_AMBIENCE_SPRING,
        NIGHT_AMBIENCE_SUMMER, NIGHT_AMBIENCE_AUTUMN, STARRY_NIGHT_FESTIVAL_THEME,
        BEACH_AMBIENCE_1, BEACH_AMBIENCE_2
    };
    for (u32 i = 0; i < sizeof(indices); ++i) {
        if (address && address == sequenceRomAddresses[indices[i]].romAddrStart) return TRUE;
    }
    return FALSE;
}

RECOMP_HOOK("nuAuStlSeqPlayerDataSet") void christmasSequenceStart(u8 player, u8* address, u32 size) {
    stageChristmasMusic = player == NU_AU_SEQ_PLAYER0 && isBackgroundMusic((u32)address);
}
RECOMP_HOOK_RETURN("nuAuStlSeqPlayerDataSet") void christmasSequenceLoaded(void) {
    if (!stageChristmasMusic) return;
    stageChristmasMusic = FALSE;
    u8* buffer = nuAuSeqPlayer[NU_AU_SEQ_PLAYER0].data_ptr;
    if (!buffer) return;
    for (u32 i = 0; i < sizeof(christmasMusic); ++i) buffer[i] = christmasMusic[i];
}

// Set the music to winter theme everytime
RECOMP_PATCH void setLevelAudio(u16 mapIndex, u8 season, u8 hour) {
    gCurrentAudioSequenceIndex = WINTER_THEME;
    gAudioSequenceVolume = 128;
    setCurrentAudioSequence(WINTER_THEME);
}

RECOMP_HOOK_RETURN("mainGameLoopCallback") void christmasKeepMusicPlaying(void) {
    if (mainLoopCallbackCurrentIndex != MAIN_GAME || gBaseMapIndex == 0xFF ||
        !(mapControllers[MAIN_MAP_INDEX].flags & MAP_CONTROLLER_ASSETS_LOADED) ||
        (gCutsceneFlags & CUTSCENE_ACTIVE) ||
        (gCutsceneCompletionFlags & CUTSCENE_COMPLETION_OWN_AUDIO_LIGHTING) ||
        checkDailyEventBit(CUTSCENE_AUDIO_OVERRIDE) ||
        (gAudioSequences[0].flags & AUDIO_ACTIVE)) return;
    gCurrentAudioSequenceIndex = WINTER_THEME;
    gAudioSequenceVolume = 128;
    setCurrentAudioSequence(WINTER_THEME);
    setAudioSequenceVolume(WINTER_THEME, gAudioSequenceVolume);
}

#include_next "game/cutscenes.h"

// The game's loadCutscene() doesn't know this mod's banks. christmas.c and snowballFight.c start nothing but
// their own scenes, so they get the one in src/christmas/hooks.c
#define loadCutscene loadModCutscene

extern void loadModCutscene(bool morningVisit);

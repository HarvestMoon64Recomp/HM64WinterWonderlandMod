#ifndef _SKATING_H_
#define _SKATING_H_

#include "common.h"
#include "game/transition.h"

// needs game/time.h and game/gameStatus.h
#define ICE_RINK_DAY (gSeason == WINTER && 23 <= gDayOfMonth && gDayOfMonth <= 26)

#define ICE_RINK_MAP_ADDITION 2
#define ICE_INTERACTION_INDEX 30

// gRinkGuests: who the cutscene puts on the ice (bit numbers, read by the bytecode too)
#define RINK_GUEST_VISITORS 0
#define RINK_GUEST_KENT_AND_STU 1

// for the cutscene: it turns the skating on and off, the rest it only reads
extern u8 gSkatingMode;
extern u8 gPlayerOnIce;
extern u8 gSkaterTalkedTo;
extern u32 gRinkGuests;

extern void setupIceRink(void);
extern bool updateIceSkating(void);

#endif

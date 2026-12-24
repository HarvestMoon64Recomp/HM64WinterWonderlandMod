#ifndef _CHRISTMAS_H_
#define _CHRISTMAS_H_

#include "common.h"

#include "game/levelInteractions.h"

// needs game/time.h, game/weather.h and assetIndices/maps.h where these are used

/* ---- when ---------------------------------------------------------------- */

// the little hole in the harvest sprites' cave lets the player in
#define SANTA_HOLE_IS_OPEN (gSeason == WINTER)

// the four days
#define CHRISTMAS_DAYS (gSeason == WINTER && 22 < gDayOfMonth && gDayOfMonth < 27)
// Santa stands by his packed sleigh
#define CHRISTMAS_EVE (gSeason == WINTER && gDayOfMonth == 24)
// his present lies by the bed, he sleeps, and it snows
#define CHRISTMAS_DAY (gSeason == WINTER && gDayOfMonth == 25)
// the work is done, until the next year
#define AFTER_CHRISTMAS (gSeason == WINTER && 24 < gDayOfMonth)

// a new game starts on this day of winter. skaters[] in christmas.c and ICE_RINK_DAY in skating.h go with it
#define CHRISTMAS_FIRST_DAY 23
// somebody is on the ice. On Christmas Eve only until the church opens
#define RINK_HOURS (7 < gHour && gHour < (gDayOfMonth == 24 ? 18 : 21))
// the day after: he is on the square's ice, and nowhere else
#define SANTA_IS_SKATING (gSeason == WINTER && gDayOfMonth == 26 && RINK_HOURS)

/* ---- music --------------------------------------------------------------- */

// the song of Santa's four maps
#define SANTA_VILLAGE_THEME STARRY_NIGHT_FESTIVAL_THEME
#define SANTA_VILLAGE_VOLUME 128
#define SANTA_TUNNEL_VOLUME 64

/* -------------------------------------------------------------------------- */

#define IS_SANTA_LEVEL(mapIndex) (SANTA_TUNNEL <= (mapIndex) && (mapIndex) <= SANTA_HOUSE)

// the clearing's map additions, and their slots: its two doors, open
#define SANTA_WORKSHOP_DOOR 0
#define SANTA_HOUSE_DOOR 1

// for the cutscene: who is on the ice. 0 nobody, 1 to 4 the company of Winter 23 to 26
extern u8 gChristmasSkaters;
// who comes along after the concert. 0 Maria, 1 Elli, 2 Ann
extern u8 gChristmasCompanion;

extern void startChristmasGame(void);
extern void setupChristmasRink(void);
extern void keepSkatersOffTheMaps(void);
extern bool isSantaComing(void);
extern bool startSantasVisit(void);
extern bool isChristmasOver(void);
extern bool sayChristmasLine(u8 npc);
extern bool showSantasHole(void);
extern bool handleSantaLevelInteractions(u16 mapIndex, u8 levelInteractionIndex, LevelInteractionsInfo *info);
extern void setupChristmasPeople(void);
extern bool talkToChristmasPeople(void);
extern void updateChristmas(void);

#endif

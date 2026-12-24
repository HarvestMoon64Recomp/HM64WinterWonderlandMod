#ifndef _SNOWBALL_FIGHT_H_
#define _SNOWBALL_FIGHT_H_

#include "common.h"

// Kent and Stu ask on this day, from when it gets light until this hour
#define SNOWBALL_DAY (gSeason == WINTER && gDayOfMonth == 25)
#define SNOWBALL_FIRST_HOUR 6
#define SNOWBALL_LAST_HOUR 17

// what the cutscene (snowballFight.cutscene) and snowballFight.c tell each other
#define SNOWBALL_OFF 0
#define SNOWBALL_NEW_GAME 1     // by the cutscene: nobody has won a round
#define SNOWBALL_NEW_ROUND 2    // by the cutscene: everybody to their places
#define SNOWBALL_READY 3        // back from snowballFight.c: they are there
#define SNOWBALL_PLAYING 4      // by the cutscene
#define SNOWBALL_ROUND_OVER 5   // back from snowballFight.c: gSnowballRoundWinner and gSnowballWinner
#define SNOWBALL_ARRIVING 6     // until the cutscene has set everything up

#define SNOWBALL_NOBODY 0
#define SNOWBALL_PLAYER 1
#define SNOWBALL_BOYS 2
#define SNOWBALL_EVEN 3

extern u8 gSnowballState;
extern u8 gSnowballRound;
extern u8 gSnowballRoundWinner;
extern u8 gSnowballWinner;
extern u8 gSnowballPrize;       // 1 the sweets are in the rucksack, 2 there was no room

extern bool startSnowballInvitation(void);
extern void startSnowballFight(void);
extern void endSnowballFight(void);
extern bool updateSnowballFight(void);

#endif

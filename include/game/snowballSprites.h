#ifndef _SNOWBALL_SPRITES_H_
#define _SNOWBALL_SPRITES_H_

#include "common.h"

// the pictures of the snowball fight, in the order of sprites/make_sprites.py

extern u16 snowballAnimationScripts[];

#define SNOWBALL_ANIMATION_FLYING 0
#define SNOWBALL_ANIMATION_HELD 1       // 1, 2 and 3 of them
#define SNOWBALL_ANIMATION_SPLAT 4
#define SNOWBALL_ANIMATION_PILE 5
#define SNOWBALL_ANIMATION_SCORE_YOU 6  // with 0 to 3 hits
#define SNOWBALL_ANIMATION_SCORE_BOYS 10
#define SNOWBALL_ANIMATION_DIGITS 14
#define SNOWBALL_ANIMATION_LAST_DIGITS 24

#endif

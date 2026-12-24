// Without an include guard: a .cutscene file finds this one twice
#include_next "assetIndices/entities.h"

// Only known when the game runs.
#ifdef _LANGUAGE_C
extern unsigned short ENTITY_ASSET_SANTA;
extern unsigned short ENTITY_ASSET_SNOWBALL;
#endif

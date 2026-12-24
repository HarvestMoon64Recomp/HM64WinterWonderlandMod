#include "modding.h"
#include "common.h"
#include "assetIndices/maps.h"
#include "game/level.h"
#include "game/time.h"
#include "game/weather.h"
#include "system/map.h"
#include "system/mapController.h"

typedef struct { u32 destination, source, size; } WinterTransfer;
typedef struct { u16 map, winterMap, first, count; } WinterMap;
#include "winter_maps.inc"
extern MapDataAddress mapDataAddresses[MAX_MAP_ADDRESSES];
// src/christmas/hooks.c gives this map a rink, and another layout with it
extern MapDataAddress originalSquareWinter;

RECOMP_HOOK_RETURN("dmaMapAssets") void winterMapTextures(void) {
    MapController* controller = &mapControllers[MAIN_MAP_INDEX];
    u16 map = controller->mapIndex;
    if (!(controller->flags & MAP_CONTROLLER_ASSETS_LOADED) || !controller->mapDataIndex) return;
    for (u32 i = 0; i < sizeof(winterMaps) / sizeof(winterMaps[0]); i++) {
        const WinterMap* entry = &winterMaps[i];
        if (entry->map != map) continue;
        MapDataAddress* normal = &mapDataAddresses[map];
        MapDataAddress* winter = entry->winterMap == SQUARE_WINTER ? &originalSquareWinter : &mapDataAddresses[entry->winterMap];
        if (!(normal->flags & MAP_DATA_ADDRESS_ACTIVE) || !(winter->flags & MAP_DATA_ADDRESS_ACTIVE)) return;
        u32 normalSize = (u32)normal->romEnd - (u32)normal->romStart;
        u32 winterSize = (u32)winter->romEnd - (u32)winter->romStart;
        u8* buffer = (u8*)controller->mapDataIndex;
        for (u32 j = entry->first; j < (u32)entry->first + entry->count; j++) {
            const WinterTransfer* transfer = &winterTransfers[j];
            if (transfer->destination + transfer->size > normalSize || transfer->source + transfer->size > winterSize) continue;
            nuPiReadRom((u32)winter->romStart + transfer->source, buffer + transfer->destination, transfer->size);
        }
        return;
    }
}

static u8 actualWeather;
RECOMP_HOOK("setWeatherSprites") void winterWeatherStart(void) {
    actualWeather = gWeather;
    gWeather = SNOW;
}
RECOMP_HOOK_RETURN("setWeatherSprites") void winterWeatherEnd(void) {
    gWeather = actualWeather;
}

// Keep the regular ground objects snowy but make the crops not snowy so it doesn't affect the gameplay
RECOMP_HOOK_RETURN("loadLevelGroundObjects") void winterGroundDecorations(void) {
    switch (gBaseMapIndex) {
        case FARM: case RANCH: case MOUNTAIN_1: case MOUNTAIN_2:
        case TOP_OF_MOUNTAIN_1: case MOON_MOUNTAIN: case POND:
            setGroundObjectBitmap(MAIN_MAP_INDEX, 1, 0x1F, 0, 8.0f, 0);
            setGroundObjectBitmap(MAIN_MAP_INDEX, 3, 0x21, 0, 8.0f, 0);
            setGroundObjectBitmap(MAIN_MAP_INDEX, 4, 0x24, 0, 8.0f, 0);
            setGroundObjectBitmap(MAIN_MAP_INDEX, 0x2C, 0x20, 16.0f, 8.0f, 16.0f);
            setGroundObjectBitmap(MAIN_MAP_INDEX, 0x2D, 0x25, 16.0f, 8.0f, 16.0f);
            break;
    }
}

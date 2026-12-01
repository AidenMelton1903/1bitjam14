#include <stdint.h>
#include "../raylib/include/raylib.h"
#include "../enemy.h"
#include "../bubble.h"
#include "../crate.h"

uint8_t mapMoveablef5[] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,1,1,1,1,2,1,1,1,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,
    0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

Enemy enemiesf5[] = {
    {
        .xPosTile = 4,
        .yPosTile = 6,
        .facing = 1,
    },
    {
        .xPosTile = 11,
        .yPosTile = 6,
        .facing = 3,
    },
};

Bubble bubblesf5[] = {
    {
        .position = {.x = 112, .y = 144},
        .tilePosition = {.x = 7, .y = 9},
        .moving = false,
        .hasCaptive = false,
    },
    {
        .position = {.x = 112, .y = 128},
        .tilePosition = {.x = 7, .y = 8},
        .moving = false,
        .hasCaptive = false,
    },
};

Crate cratesf5[] = {
    {
        .position = {.x = 96, .y = 160},
        .tilePosition = {.x = 6, .y = 10},
        .moving = false,
    },
    {
        .position = {.x = 112, .y = 176},
        .tilePosition = {.x = 7, .y = 11},
        .moving = false,
    },
    {
        .position = {.x = 128, .y = 160},
        .tilePosition = {.x = 8, .y = 10},
        .moving = false,
    },
    {
        .position = {.x = 144, .y = 160},
        .tilePosition = {.x = 9, .y = 10},
        .moving = false,
    },
};

char mapStringf5[] = "res/floor5Map.png";
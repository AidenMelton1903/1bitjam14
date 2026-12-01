#include <stdint.h>
#include "../raylib/include/raylib.h"
#include "../enemy.h"
#include "../bubble.h"
#include "../crate.h"

uint8_t mapMoveablef6[] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,1,1,1,2,0,0,0,0,0,0,0,
    0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,
    0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,
    0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,
    0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,0,
    0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,
    0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,
    0,0,0,0,0,1,1,1,1,1,1,1,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

Enemy enemiesf6[] = {
    {
        .xPosTile = 7,
        .yPosTile = 7,
        .facing = 1,
    },
    {
        .xPosTile = 6,
        .yPosTile = 7,
        .facing = 3,
    },
    {
        .xPosTile = 8,
        .yPosTile = 9,
        .facing = 3,
    },
};

Bubble bubblesf6[] = {
    {
        .position = {.x = 96, .y = 176},
        .tilePosition = {.x = 6, .y = 11},
        .moving = false,
        .hasCaptive = false,
    },
    {
        .position = {.x = 112, .y = 176},
        .tilePosition = {.x = 7, .y = 11},
        .moving = false,
        .hasCaptive = false,
    },
};

Crate cratesf6[] = {
    {
        .position = {.x = 96, .y = 144},
        .tilePosition = {.x = 6, .y = 9},
        .moving = false,
    },
    {
        .position = {.x = 112, .y = 160},
        .tilePosition = {.x = 7, .y = 10},
        .moving = false,
    },
};

char mapStringf6[] = "res/floor6Map.png";
#include <stdint.h>
#include "../raylib/include/raylib.h"
#include "../enemy.h"
#include "../bubble.h"
#include "../crate.h"

uint8_t mapMoveablef4[] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,1,2,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,
    0,0,0,0,0,1,1,1,1,1,0,0,0,0,0,0,
    0,0,0,0,0,0,1,1,1,1,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
};

Enemy enemiesf4[] = {
    {
        .xPosTile = 10,
        .yPosTile = 3,
        .facing = 0,
    },
    {
        .xPosTile = 11,
        .yPosTile = 4,
        .facing = 3,
    },
};

Bubble bubblesf4[] = {
    {
        .position = {.x = 128, .y = 192},
        .tilePosition = {.x = 8, .y = 12},
        .moving = false,
        .hasCaptive = false,
    },
    {
        .position = {.x = 128, .y = 176},
        .tilePosition = {.x = 8, .y = 11},
        .moving = false,
        .hasCaptive = false,
    },
};

Crate cratesf4[] = {
    {
        .position = {.x = 96, .y = 112},
        .tilePosition = {.x = 6, .y = 7},
        .moving = false,
    },
    {
        .position = {.x = 112, .y = 128},
        .tilePosition = {.x = 7, .y = 8},
        .moving = false,
    },
    {
        .position = {.x = 96, .y = 144},
        .tilePosition = {.x = 6, .y = 9},
        .moving = false,
    },
};

char mapStringf4[] = "res/floor4Map.png";
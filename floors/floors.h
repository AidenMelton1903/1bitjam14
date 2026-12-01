#include "floor1.h"
#include "floor2.h"
#include "floor3.h"
#include "floor4.h"
#include "floor5.h"
#include "floor6.h"
#include "floor7.h"
#include "../raylib/include/raylib.h"
#include "../customTypes.h"
#include "../enemy.h"
#include "../bubble.h"
#include "../crate.h"

uint8_t* levelCollisions[] = {(uint8_t*)&mapMoveablef1, (uint8_t*)&mapMoveablef2, (uint8_t*)&mapMoveablef3, 
(uint8_t*)&mapMoveablef4, (uint8_t*)&mapMoveablef5, (uint8_t*)&mapMoveablef6, (uint8_t*)&mapMoveablef7};
char* levelTextures[] = {mapStringf1,mapStringf2,mapStringf3,mapStringf4,mapStringf5,mapStringf6,mapStringf7};
Vector2 playerPositions[] = {{.x = 32, .y = 32},{.x = 112, .y = 224},{.x = 96, .y = 144},
{.x = 96, .y = 192},{.x = 112, .y = 192},{.x = 144, .y = 192},{.x = 112, .y = 160}};

Enemy* enemies[] = {enemiesf1, enemiesf2, enemiesf3, enemiesf4, enemiesf5, enemiesf6, NULL};
Bubble* bubbles[] = {NULL, bubblesf2, bubblesf3, bubblesf4, bubblesf5, bubblesf6, NULL};
Crate* crates[] = {NULL, NULL, cratesf3, cratesf4, cratesf5, cratesf6, NULL};

int enemyNumbers[] = {3,2,1,2,2,3,0};
int bubbleNumbers[] = {0,1,1,2,2,2,0};
int crateNumbers[] = {0,0,1,3,4,2,0};

void drawMap(Texture2D sprite){
    Rectangle sourceRec = { 0.0f, 0.0f, sprite.width, sprite.height };
    Vector2 position = (Vector2){.x = 0, .y = 0};

    DrawTextureRec(sprite, sourceRec, position, WHITE);
}
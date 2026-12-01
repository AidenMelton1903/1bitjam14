#ifndef enemyDotHayche
#define enemyDotHayche

#include "customTypes.h"

typedef struct {
    int xPosTile;
    int yPosTile;
    int facing;
} Enemy;

Vector2I facingToVecti(Enemy enemyStruct){
    if(enemyStruct.facing == 0){
        return (Vector2I){.x = 0, .y = 1};
    }
    if(enemyStruct.facing == 1){
        return (Vector2I){.x = 1, .y = 0};
    }
    if(enemyStruct.facing == 2){
        return (Vector2I){.x = 0, .y = -1};
    }
    else{
        return (Vector2I){.x = -1, .y = 0};
    }
}

void drawEnemy(Enemy enemyStruct, Texture2D spriteSheet){
    float worldPosX = (float)(enemyStruct.xPosTile*16);
    float worldPosY = (float)(enemyStruct.yPosTile*16);

    Vector2 position = {.x = worldPosX, .y = worldPosY};

    Rectangle sourceRect = {
        .x = enemyStruct.facing * 16,
        .y = 0,
        .width = 16,
        .height = 16,
    };
    
    DrawTextureRec(spriteSheet, sourceRect, position, WHITE);
}

void drawEnemies(Enemy* enemies, int numEnemies, Texture2D spriteSheet){
    for(int i = 0; i < numEnemies; i ++){
        drawEnemy(enemies[i],spriteSheet);
    }
}

#endif
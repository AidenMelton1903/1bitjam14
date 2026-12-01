#ifndef crateDotHayche
#define crateDotHayche

#include "customTypes.h"
#include "raylib.h"

typedef struct {
    Vector2 position;
    Vector2I tilePosition;
    Vector2 targetPos;
    Vector2 movementDirection;
    bool moving;
} Crate;

void drawCrate(Crate crateStruct, Texture2D spriteSheet){
    Rectangle sourceRect = {
        .x = 0,
        .y = 0,
        .width = 16,
        .height = 16,
    };
    
    DrawTextureRec(spriteSheet, sourceRect, crateStruct.position, WHITE);
}


void drawCrates(Crate* crates, int numCrates, Texture2D spriteSheet){
    for(int i = 0; i < numCrates; i ++){
        drawCrate(crates[i],spriteSheet);
    }
}

#endif
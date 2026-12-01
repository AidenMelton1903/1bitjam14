#ifndef bubbleDotHayche
#define bubbleDotHayche

#include "customTypes.h"
#include "raylib.h"

typedef struct {
    Vector2 position;
    Vector2I tilePosition;
    Vector2 targetPos;
    Vector2 movementDirection;
    bool moving;
    bool hasCaptive;
} Bubble;

void drawBubble(Bubble bubbleStruct, Texture2D spriteSheet){
    Rectangle sourceRect = {
        .x = bubbleStruct.hasCaptive*16,
        .y = 0,
        .width = 16,
        .height = 16,
    };
    
    DrawTextureRec(spriteSheet, sourceRect, bubbleStruct.position, WHITE);
}


void drawBubbles(Bubble* bubbles, int numBubbles, Texture2D spriteSheet){
    for(int i = 0; i < numBubbles; i ++){
        drawBubble(bubbles[i],spriteSheet);
    }
}

#endif
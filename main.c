#include "raylib/include/raylib.h"
#include "raylib/include/raymath.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "enemy.h"
#include "bubble.h"
#include "crate.h"
#include "floors/floors.h"
#include "customTypes.h"

uint8_t *mapMoveable;

Vector2 targetPos = { 32,32 };

typedef struct {
    Texture2D spriteSheet;
    Vector2 position;
    Vector2 velocity;
    Rectangle sourceRect;
    bool flipped;
} Player;

//movement/tile stuff
uint8_t moveabilityAtLoc(int x, int y){
    return mapMoveable[(16 * y) + x];
}

Vector2I worldToTile(Vector2 pos){
    return (Vector2I){
        .x = (int)(pos.x/16),
        .y = (int)(pos.y/16),
    };
}

bool posInWorld(Vector2I pos){
    if(pos.x < 0 || pos.x > 15){
        return false;
    }
    if(pos.y < 0 || pos.y > 15){
        return false;
    }
    return true;
}

bool bubbleAtLocation(Vector2I checkedPos, Bubble bubbleArray[], int numBubbles){
    for(int i = 0; i < numBubbles; i++){
        if(bubbleArray[i].tilePosition.x == checkedPos.x && bubbleArray[i].tilePosition.y == checkedPos.y){
            return true;
        }
    }
    return false;
}

typedef struct{
    Bubble* bubble;
    bool exists;
} BubbleOption;

BubbleOption getBubbleAtLocation(Vector2I checkedPos, Bubble bubbleArray[], int numBubbles){
    for(int i = 0; i < numBubbles; i++){
        if(bubbleArray[i].tilePosition.x == checkedPos.x && bubbleArray[i].tilePosition.y == checkedPos.y){
            return (BubbleOption){.bubble = &bubbleArray[i], .exists = true};
        }
    }
    return (BubbleOption){.bubble = &bubbleArray[0], .exists = false};;
}

//enemy stuff
bool checkIfPlayerInSight(Enemy enemyStruct, Player* playerStruct, Bubble bubbleArray[], int numBubbles){
    Vector2I playerPos = worldToTile(playerStruct->position);
    Vector2I enemyPos = {.x = enemyStruct.xPosTile, .y = enemyStruct.yPosTile};
    Vector2I facingDirection = facingToVecti(enemyStruct);
    Vector2I studiedPos = enemyPos;

    while(moveabilityAtLoc(studiedPos.x,studiedPos.y) != 0 
    && posInWorld(studiedPos)
    && !bubbleAtLocation(studiedPos, bubbleArray, numBubbles)){
        if(studiedPos.x == playerPos.x && studiedPos.y == playerPos.y) return true;
        studiedPos = Vector2IAdd(studiedPos,facingDirection);
    }
    return false;
}

bool enemiesCanSeePlayer(Enemy* enemies, int numEnemies, Player* playerStruct, Bubble bubbleArray[], int numBubbles){
    for(int i = 0; i < numEnemies; i++){
        bool seen = checkIfPlayerInSight(enemies[i],playerStruct, bubbleArray, numBubbles);
        if(seen){
            return true;
        }
    }
    return false;
}

typedef struct{
    Enemy* enemy;
    int enemyNumber;
    bool exists;
} EnemyOption;

EnemyOption getEnemyAtLocation(Vector2I position, Enemy* enemies, int numEnemies){
    for(int i = 0; i < numEnemies; i++){
        if(enemies[i].xPosTile == position.x && enemies[i].yPosTile == position.y){
            return (EnemyOption){ .enemy = &enemies[i], .enemyNumber = i,  .exists = true };
        }
    }
    return (EnemyOption){ .enemy = &enemies[0], .enemyNumber = 0, .exists = false };
}

bool crateAtLocation(Vector2I checkedPos, Crate crateArray[], int numCrates);

//bubble stuff
void kickBubble(Bubble* bubbleStruct, Vector2 playerPosition){
    bubbleStruct->moving = true;
    bubbleStruct->tilePosition = worldToTile(bubbleStruct->position);
    Vector2 moveDirection = Vector2Normalize(Vector2Subtract(bubbleStruct->position,playerPosition));
    bubbleStruct->movementDirection = moveDirection;
    bubbleStruct->targetPos = Vector2Add(playerPosition,Vector2Scale(moveDirection,16));
}

bool moveBubble(Bubble* bubbleStruct, float delta, Bubble bubbleArray[], int numBubble, Enemy* enemyArray, int* numEnemy, Crate crateArray[], int numCrates){
    Vector2 distToTarget = Vector2Subtract(bubbleStruct->targetPos,bubbleStruct->position);
    Vector2 moveAmount = Vector2Scale(Vector2Normalize(bubbleStruct->movementDirection),delta*96);
    Vector2 distPostMove = Vector2Subtract(bubbleStruct->targetPos,Vector2Add(bubbleStruct->position,moveAmount));

    //we have not yet overshot
    if(Vector2Length(distToTarget) > Vector2Length(distPostMove)){
        bubbleStruct->position = Vector2Add(bubbleStruct->position,moveAmount);
        return bubbleStruct->moving;
    }

    //we have overshot
    bubbleStruct->position = bubbleStruct->targetPos;
    Vector2 newHypotheticalPos = Vector2Add(bubbleStruct->position,Vector2Scale(Vector2Normalize(bubbleStruct->movementDirection),16));
    Vector2I newCoord = worldToTile(newHypotheticalPos);

    //check if there is an enemy at this location
    EnemyOption enemOption = getEnemyAtLocation(bubbleStruct->tilePosition, enemyArray, *numEnemy);
    if(enemOption.exists == true && !bubbleStruct->hasCaptive){
        //get rid of enemy at this location
        if(*numEnemy < 2){
            *numEnemy = 0;
        }
        else{
            enemyArray[enemOption.enemyNumber] = enemyArray[*numEnemy-1];
            *numEnemy = *numEnemy-1;
        }

        //stop bubble
        bubbleStruct->hasCaptive = true;
        bubbleStruct->moving = false;
        return bubbleStruct->moving;
    }

    //there is no path forward
    EnemyOption enemOptionFuture = getEnemyAtLocation(newCoord, enemyArray, *numEnemy);
    if(moveabilityAtLoc(newCoord.x,newCoord.y) == 0 
    || !posInWorld(newCoord)
    || bubbleAtLocation(newCoord, bubbleArray, numBubble)
    || crateAtLocation(newCoord, crateArray, numCrates)
    || (enemOptionFuture.exists && bubbleStruct->hasCaptive)){
        bubbleStruct->moving = false;
        return bubbleStruct->moving;
    }
    
    bubbleStruct->targetPos = newHypotheticalPos;
    bubbleStruct->tilePosition = newCoord;
    return bubbleStruct->moving;
}

bool moveBubbles(float delta, Bubble bubbleArray[], int numBubble, Enemy enemyArray[], int* numEnemy, Crate crateArray[], int numCrates){
    bool bubbleIsMoving = false;
    for(int i = 0; i < numBubble; i++){
        if(bubbleArray[i].moving){
            bubbleIsMoving = true;
            moveBubble(&bubbleArray[i],delta,bubbleArray,numBubble,enemyArray,numEnemy,crateArray,numCrates);
        }
    }
    return bubbleIsMoving;
}

//crate stuff
typedef struct{
    Crate* crate;
    bool exists;
} CrateOption;

CrateOption getCrateAtLocation(Vector2I checkedPos, Crate crateArray[], int numCrates){
    for(int i = 0; i < numCrates; i++){
        if(crateArray[i].tilePosition.x == checkedPos.x && crateArray[i].tilePosition.y == checkedPos.y){
            return (CrateOption){.crate = &crateArray[i], .exists = true};
        }
    }
    return (CrateOption){.crate = &crateArray[0], .exists = false};
}

bool crateAtLocation(Vector2I checkedPos, Crate crateArray[], int numCrates){
    for(int i = 0; i < numCrates; i++){
        if(crateArray[i].tilePosition.x == checkedPos.x && crateArray[i].tilePosition.y == checkedPos.y){
            return true;
        }
    }
    return false;
}

void kickCrate(Crate* crateStruct, Vector2 playerPosition, 
Crate crateArray[], int numCrates, Bubble bubbleArray[], int numBubble, Enemy* enemyArray, int numEnemy){
    crateStruct->tilePosition = worldToTile(crateStruct->position);
    Vector2 moveDirection = Vector2Normalize(Vector2Subtract(crateStruct->position,playerPosition));
    crateStruct->movementDirection = moveDirection;
    crateStruct->targetPos = Vector2Add(crateStruct->position,Vector2Scale(moveDirection,16));
    Vector2I newTilePos = worldToTile(Vector2Add(crateStruct->position,Vector2Scale(crateStruct->movementDirection,16)));
    EnemyOption enemOption = getEnemyAtLocation(newTilePos,enemyArray,numEnemy);
    if(moveabilityAtLoc(newTilePos.x,newTilePos.y) == 0 
    || !posInWorld(newTilePos)
    || bubbleAtLocation(newTilePos, bubbleArray, numBubble)
    || crateAtLocation(newTilePos, crateArray, numCrates)
    || enemOption.exists){
        crateStruct->moving = false;
        return;
    }
    crateStruct->moving = true;
}

bool moveCrate(Crate* crateStruct, float delta){
    Vector2 distToTarget = Vector2Subtract(crateStruct->targetPos,crateStruct->position);
    Vector2 moveAmount = Vector2Scale(Vector2Normalize(crateStruct->movementDirection),delta*64);
    Vector2 distPostMove = Vector2Subtract(crateStruct->targetPos,Vector2Add(crateStruct->position,moveAmount));

    //we have not yet overshot
    if(Vector2Length(distToTarget) > Vector2Length(distPostMove)){
        crateStruct->position = Vector2Add(crateStruct->position,moveAmount);
        return crateStruct->moving;
    }

    //we have overshot
    crateStruct->position = crateStruct->targetPos;
    Vector2I newCoord = worldToTile(crateStruct->position);
    crateStruct->moving = false;
    crateStruct->tilePosition = newCoord;
    return crateStruct->moving;
}

bool moveCrates(float delta, Crate crateArray[], int numCrate, Enemy enemyArray[], int* numEnemy){
    bool crateIsMoving = false;
    for(int i = 0; i < numCrate; i++){
        if(crateArray[i].moving){
            crateIsMoving = true;
            moveCrate(&crateArray[i],delta);
        }
    }
    return crateIsMoving;
}


//misc
void loadMap(int levelIdx, bool* gameDone, Texture2D* mapTexture, Player* player, 
Enemy** levelEnemies, int* numEnemies, Bubble** levelBubbles, int* numBubbles, Crate** levelCrates, int* numCrates){
    if (levelIdx >= 7) {
        *gameDone = true;
        return;
    }

    UnloadTexture(*mapTexture);
    *mapTexture = LoadTexture(levelTextures[levelIdx]);

    memcpy(mapMoveable,levelCollisions[levelIdx],16 * 16 * sizeof(uint8_t));
    player->position = playerPositions[levelIdx];

    targetPos = playerPositions[levelIdx];

    *numEnemies = enemyNumbers[levelIdx];
    free(levelEnemies);
    *levelEnemies = (Enemy*)malloc(enemyNumbers[levelIdx] * sizeof(Enemy));
    memcpy(*levelEnemies,enemies[levelIdx],enemyNumbers[levelIdx] * sizeof(Enemy));    


    *numBubbles = bubbleNumbers[levelIdx];
    free(levelBubbles);
    *levelBubbles = (Bubble*)malloc(bubbleNumbers[levelIdx] * sizeof(Bubble));
    memcpy(*levelBubbles,bubbles[levelIdx],bubbleNumbers[levelIdx] * sizeof(Bubble));

    *numCrates = crateNumbers[levelIdx];
    free(levelCrates);
    *levelCrates = (Crate*)malloc(crateNumbers[levelIdx] * sizeof(Crate));
    memcpy(*levelCrates,crates[levelIdx],crateNumbers[levelIdx] * sizeof(Crate));   
}

//player stuff
void drawPlayer(Player playerStruct, int numFrames, int currentFrame){
    int frameWidth = playerStruct.spriteSheet.width / numFrames;
    int frameHeight = playerStruct.spriteSheet.height;

    float width = (float)frameWidth;
    if (playerStruct.flipped) width = -width;
    playerStruct.sourceRect.width = width;
    
    Vector2 position = playerStruct.position;

    playerStruct.sourceRect.x = (float)currentFrame * frameWidth;
    DrawTextureRec(playerStruct.spriteSheet, playerStruct.sourceRect, position, WHITE);
}

bool canMoveThere(Vector2 position){
    int x = (int)(position.x/16);
    int y = (int)(position.y/16);

    uint8_t moveable = moveabilityAtLoc(x,y);
    bool inBounds = posInWorld((Vector2I){.x = x, .y = y});

    if(moveable && inBounds){
        return true;
    }
    return false;
}

void setMovePosition(Vector2 newMovementAmount, Vector2* movementAmount, Vector2* targetPos){
    Vector2 newTargetPos = Vector2Add(*targetPos,newMovementAmount);
    if(!canMoveThere(newTargetPos)){
        return;
    }
    *movementAmount = newMovementAmount;
    *targetPos = newTargetPos;
    return;
}

typedef struct{
    bool caught;
    bool nextLevel;
} LevelStatus;

const LevelStatus defaultLevelStatus = {.caught = false, .nextLevel = false};

LevelStatus postMovestuff(Player* playerStruct, Enemy* enemies, int numEnemies, Bubble bubbleArray[], int numBubbles){
    if (enemiesCanSeePlayer(enemies, numEnemies, playerStruct, bubbleArray, numBubbles)){
        return (LevelStatus){.caught = true, .nextLevel = false};
    }
    Vector2I playerPosTile = worldToTile(playerStruct->position);
    if (moveabilityAtLoc(playerPosTile.x,playerPosTile.y) == 2) {
        return (LevelStatus){.caught = false, .nextLevel = true};
    }
    return defaultLevelStatus;
}

LevelStatus movePlayer(float delta, Player* playerStruct, Enemy* enemies, int numEnemies,
Bubble bubbleArray[], int numBubbles, Crate crateArray[], int numCrates){
    static bool moving = false;
    static Vector2 movementAmount = {.x = 0, .y = 0};
    static bool transitionalBool = false;
    LevelStatus levelStatus = {.caught = false, .nextLevel = false};

    if(moving){
        playerStruct->sourceRect.y = 0;
        transitionalBool = false;
        float currentDist = Vector2Length(Vector2Subtract(targetPos,playerStruct->position));
        Vector2 newPos = Vector2Add(playerStruct->position, Vector2Scale(movementAmount, 3 * delta));
        float newDist = Vector2Length(Vector2Subtract(targetPos,newPos));
        //we have not yet overshot
        if(currentDist > newDist){
            playerStruct->position = newPos;
            return levelStatus;
        }
        //we have overshot (movement is complete)
        else{
            playerStruct->position = targetPos;
            moving = false;
            levelStatus = postMovestuff(playerStruct,enemies,numEnemies,bubbleArray,numBubbles);
            return levelStatus;
        }
    }
    else{
        if(!transitionalBool){
            transitionalBool = true;
        }
        else{
            playerStruct->sourceRect.y = 16;
        }
    }

    if (IsKeyDown(KEY_D)){
        playerStruct->flipped = false;
        Vector2 newMovementAmount = (struct Vector2){.x = 16, .y = 0};
        Vector2I targetTile = worldToTile(Vector2Add(playerStruct->position,newMovementAmount));
        if(bubbleAtLocation(targetTile,bubbleArray,numBubbles) || crateAtLocation(targetTile,crateArray,numCrates)){
            BubbleOption bubbleOption = getBubbleAtLocation(targetTile,bubbleArray,numBubbles);
            if(bubbleOption.exists){
                kickBubble(bubbleOption.bubble,playerStruct->position);
            }
            CrateOption crateOption = getCrateAtLocation(targetTile,crateArray,numCrates);
            if(crateOption.exists){
                kickCrate(crateOption.crate,playerStruct->position,crateArray,numCrates,bubbleArray,numBubbles,enemies,numEnemies);
            }
            return levelStatus;
        }
        setMovePosition(newMovementAmount, &movementAmount, &targetPos);
        moving = true;
        return levelStatus;
    }
    if (IsKeyDown(KEY_A)){ 
        playerStruct->flipped = true;
        Vector2 newMovementAmount = (struct Vector2){.x = -16, .y = 0};
        Vector2I targetTile = worldToTile(Vector2Add(playerStruct->position,newMovementAmount));
        if(bubbleAtLocation(targetTile,bubbleArray,numBubbles) || crateAtLocation(targetTile,crateArray,numCrates)){
            BubbleOption bubbleOption = getBubbleAtLocation(targetTile,bubbleArray,numBubbles);
            if(bubbleOption.exists){
                kickBubble(bubbleOption.bubble,playerStruct->position);
            }
            CrateOption crateOption = getCrateAtLocation(targetTile,crateArray,numCrates);
            if(crateOption.exists){
                kickCrate(crateOption.crate,playerStruct->position,crateArray,numCrates,bubbleArray,numBubbles,enemies,numEnemies);
            }
            return levelStatus;
        }
        setMovePosition(newMovementAmount, &movementAmount, &targetPos);
        moving = true;
        return levelStatus;
    }
    if (IsKeyDown(KEY_S)){
        Vector2 newMovementAmount = (struct Vector2){.x = 0, .y = 16};
        Vector2I targetTile = worldToTile(Vector2Add(playerStruct->position,newMovementAmount));
        if(bubbleAtLocation(targetTile,bubbleArray,numBubbles) || crateAtLocation(targetTile,crateArray,numCrates)){
            BubbleOption bubbleOption = getBubbleAtLocation(targetTile,bubbleArray,numBubbles);
            if(bubbleOption.exists){
                kickBubble(bubbleOption.bubble,playerStruct->position);
            }
            CrateOption crateOption = getCrateAtLocation(targetTile,crateArray,numCrates);
            if(crateOption.exists){
                kickCrate(crateOption.crate,playerStruct->position,crateArray,numCrates,bubbleArray,numBubbles,enemies,numEnemies);
            }
            return levelStatus;
        }
        setMovePosition(newMovementAmount, &movementAmount, &targetPos);
        moving = true;
        return levelStatus;
    }

    if (IsKeyDown(KEY_W)){
        Vector2 newMovementAmount = (struct Vector2){.x = 0, .y = -16};
        Vector2I targetTile = worldToTile(Vector2Add(playerStruct->position,newMovementAmount));
        if(bubbleAtLocation(targetTile,bubbleArray,numBubbles) || crateAtLocation(targetTile,crateArray,numCrates)){
            BubbleOption bubbleOption = getBubbleAtLocation(targetTile,bubbleArray,numBubbles);
            if(bubbleOption.exists){
                kickBubble(bubbleOption.bubble,playerStruct->position);
            }
            CrateOption crateOption = getCrateAtLocation(targetTile,crateArray,numCrates);
            if(crateOption.exists){
                kickCrate(crateOption.crate,playerStruct->position,crateArray,numCrates,bubbleArray,numBubbles,enemies,numEnemies);
            }
            return levelStatus;
        }
        setMovePosition(newMovementAmount, &movementAmount, &targetPos);
        moving = true;
        return levelStatus;
    }

    return levelStatus;
}

int main(void) {
    SetTargetFPS(60); 

    mapMoveable = (uint8_t*)malloc((16*16) * sizeof(uint8_t));
    memcpy(mapMoveable,levelCollisions[0],16 * 16 * sizeof(uint8_t));

    int windowWidth = 16*16;
    int windowHeight = 16*16;

    int numFrames = 4;
    int currentFrame = 0;

    int levelIdx = 0;

    
    Enemy* levelEnemies;
    Bubble* levelBubbles;
    Crate* levelCrates;

    int numEnemies = enemyNumbers[0];
    int numBubbles = bubbleNumbers[0];
    int numCrates = crateNumbers[0];

    InitWindow(windowWidth, windowHeight, "minishell v.0.1");

    float frameTimer = 0.0f;
    float frameLength = 0.1f;

    Player playerStruct = {
        .spriteSheet = LoadTexture("res/playerAnimations.png"),
        .position = { .x = 32, .y = 32},
        .velocity = { .x = 0, .y = 0},
        .sourceRect = { 0.0f, 16.0f, 16, 16 },
        .flipped = false,
    };

    Texture2D mapTexture = LoadTexture("res/floor1Map.png");
    Texture2D enemyTexture = LoadTexture("res/enemy.png");
    Texture2D bubbleTexture = LoadTexture("res/bubble.png");
    Texture2D crateTexture = LoadTexture("res/crate.png");

    bool gameComplete = false;

    loadMap(levelIdx,&gameComplete,&mapTexture,&playerStruct,&levelEnemies,&numEnemies,&levelBubbles,&numBubbles,&levelCrates,&numCrates);

    while (!WindowShouldClose()) {
        if(gameComplete){
            DrawText("The End!", 20, 50, 20, WHITE);
            DrawText("Thank you very much for playing,\nI know this is a bit of a sudden ending,\nbut I'm very short on time.\n\n Written in C with RayLib.", 20, 80, 10, WHITE);
            goto drawPhase;
        }
        float delta = GetFrameTime();
        frameTimer += GetFrameTime();
        
        if(moveBubbles(delta,levelBubbles,numBubbles,levelEnemies,&numEnemies,levelCrates,numCrates) 
        || moveCrates(delta,levelCrates,numCrates,levelEnemies,&numEnemies)){
            goto drawPhase;
        }

        LevelStatus levelStatus = movePlayer(delta,&playerStruct,levelEnemies,numEnemies,levelBubbles,numBubbles,levelCrates,numCrates);
        if(levelStatus.caught){
            loadMap(levelIdx,&gameComplete,&mapTexture,&playerStruct,&levelEnemies,&numEnemies,&levelBubbles,&numBubbles,&levelCrates,&numCrates);
            levelStatus = defaultLevelStatus;
        }
        else if(levelStatus.nextLevel){
            levelIdx++;
            loadMap(levelIdx,&gameComplete,&mapTexture,&playerStruct,&levelEnemies,&numEnemies,&levelBubbles,&numBubbles,&levelCrates,&numCrates);
            levelStatus = defaultLevelStatus;
        }

        drawPhase:

        if (IsKeyDown(KEY_R)){
            loadMap(levelIdx,&gameComplete,&mapTexture,&playerStruct,&levelEnemies,&numEnemies,&levelBubbles,&numBubbles,&levelCrates,&numCrates);
        }

        if (frameTimer >= frameLength) {
            frameTimer = 0.0f;
            currentFrame++;

            if (currentFrame >= numFrames) {
                currentFrame = 0;
            }
        }

        
        BeginDrawing();
        ClearBackground(BLACK);
        if(!gameComplete){
            drawMap(mapTexture);
            drawPlayer(playerStruct,numFrames,currentFrame);
            drawEnemies(levelEnemies,numEnemies,enemyTexture);
            drawBubbles(levelBubbles,numBubbles,bubbleTexture);
            drawCrates(levelCrates,numCrates,crateTexture);
        }
        EndDrawing();
    }

    UnloadTexture(playerStruct.spriteSheet);
    CloseWindow();
    return 0;
}
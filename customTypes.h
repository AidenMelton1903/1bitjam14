#ifndef customTypesH
#define customTypesH

typedef struct{
    int x;
    int y;
} Vector2I;

Vector2I Vector2IAdd(Vector2I a, Vector2I b){
    return (Vector2I){.x = a.x+b.x, .y = a.y+b.y};
}

#endif
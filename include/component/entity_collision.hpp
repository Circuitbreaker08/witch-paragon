#ifndef WITCH_COLLISION
#define WITCH_COLLISION

#include <raylib.h>

struct EntityCollision {
    Vector2 position;
    Rectangle hitbox;
    
    void move(int dx, int dy);
};

#endif
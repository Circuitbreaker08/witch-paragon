#ifndef WITCH
#define WITCH

#include <raylib.h>

#include "../../include/component/entity_collision.hpp"

struct Witch {
    EntityCollision collision;
    
    Witch();

    void tick();
    void draw();
};

#endif
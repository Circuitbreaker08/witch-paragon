#include <memory>

#include "../../include/assets/assets.hpp"
#include "../../include/mapgen.hpp"
#include "../../include/gamemanager.hpp"

#include "../../include/entity/witch.hpp"

Witch::Witch() {
    collision.hitbox = Rectangle(8, 8, 16, 16);
}

void Witch::tick() {
    float dx = (IsKeyDown(KEY_D) - IsKeyDown(KEY_A)) * GetFrameTime() * 60;
    float dy = (IsKeyDown(KEY_S) - IsKeyDown(KEY_W)) * GetFrameTime() * 60;

    collision.move(dx, dy);
}

void Witch::draw() {
    DrawTexture(get_texture(Textures::witch_eve), collision.position.x, collision.position.y - 9, WHITE);
}
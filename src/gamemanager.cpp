#include <memory>
#include <vector>
#include <random>
#include <iostream>
#include <raylib.h>

#include "../include/assets/texture_list.hpp"
#include "../include/assets/assets.hpp"
#include "../include/mapgen.hpp"
#include "../include/entity/witch.hpp"
#include "../include/debug.hpp"

#include "../include/gamemanager.hpp"

static std::mt19937 master_generator;

bool game_active;

int current_floor_num = 1;

std::shared_ptr<Floor> current_floor;

Witch witch;

void start_singleplayer() {
    master_generator = std::mt19937(60);
    set_randomizer(master_generator);
    current_floor = load_floor(1);
    witch.collision.position = Vector2(-64, -64);
    game_active = true;
}

void game_tick() {
    if (game_active) {
        witch.tick();
    }
}

void game_draw() {
    if (game_active) {
        for (std::shared_ptr<Room> room : current_floor->rooms) {
            for (std::shared_ptr<Tile> tile : room->tiles) {
                tile->draw();
            }
            #ifdef WITCH_DEBUG
            DrawRectangle(room->boundbox.x, room->boundbox.y, room->boundbox.height, room->boundbox.height, Color(235, 97, 52, 100));
            #endif
        }
        witch.draw();
    }
}
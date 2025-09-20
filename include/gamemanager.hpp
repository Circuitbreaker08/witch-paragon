#ifndef WITCH_GAMESTATE
#define WITCH_GAMESTATE

#include <vector>
#include <memory>
#include <raylib.h>

#include "../include/entity/witch.hpp"
#include "../include/mapgen.hpp"

extern Witch witch;

extern bool game_active;

extern std::shared_ptr<Floor> current_floor;

void start_singleplayer();

void game_tick();

void game_draw();

#endif
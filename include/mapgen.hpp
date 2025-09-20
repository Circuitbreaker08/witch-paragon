#ifndef WITCH_MAPGEN
#define WITCH_MAPGEN

#include <random>
#include <memory>
#include <vector>
#include <utility>
#include <raylib.h>

typedef std::pair<int, int> IntPair;

struct Theme {
    // int 1 is actual weight, int 2 is momentum
    IntPair dungeon {0, 0};
    IntPair prison = {0, 0};
    IntPair aristocratic = {0, 0};
    IntPair slime_infestation = {0, 0};
    IntPair infernal = {0, 0};
    IntPair vampiric = {0, 0};
    IntPair haunted = {0, 0};
    IntPair undead = {0, 0};
    IntPair steampunk = {0, 0};
    IntPair mine = {0, 0};
};

struct Tile {
    Vector2 position;
    Texture2D &texture;
    bool is_solid;

    Tile(Vector2 position, Texture2D &texture, bool is_solid);

    void draw();
};

struct Room {
    Rectangle boundbox;
    Theme theme;

    std::vector<std::shared_ptr<Tile>> tiles;

    void gen_debug();
};

struct Floor {
    int floor;
    std::mt19937 generator;
    std::vector<std::shared_ptr<Room>> rooms;
};

void set_randomizer(std::mt19937 generator);

std::shared_ptr<Floor> load_floor(int floor_number);

#endif
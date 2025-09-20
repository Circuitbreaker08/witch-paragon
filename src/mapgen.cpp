#include <random>
#include <memory>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <utility>
#include <raylib.h>

#include "../include/assets/texture_list.hpp"
#include "../include/assets/assets.hpp"
#include "../include/debug.hpp"

#include "../include/mapgen.hpp"

enum struct ConnectionType {
    dungeon_exit, // this state should be checked to propely indicate escape
    ladder
};

struct Connection {
    int origin_floor;
    Vector2 origin_position;
    int destination_floor;
    Vector2 destinaiton_position;

    ConnectionType type;
};

Tile::Tile(Vector2 position, Texture2D &texture, bool is_solid) : position(Vector2(position.x * 32, position.y * 32)), texture(texture), is_solid(is_solid) {};

void Tile::draw() {
    DrawTexture(texture, position.x, position.y, WHITE);
}

void Room::gen_debug() {
    boundbox = Rectangle(0, 0, 5 * 32, 7 * 32);
    for (int x = 0; x < 5; x++) {
        tiles.push_back(std::make_shared<Tile>(Tile(Vector2(x, 0), get_texture(Textures::tile_dungeon_brick_wall_cap), false)));
        tiles.push_back(std::make_shared<Tile>(Tile(Vector2(x, 1), get_texture(Textures::tile_dungeon_brick_wall), true)));
        tiles.push_back(std::make_shared<Tile>(Tile(Vector2(6, x), get_texture(Textures::tile_dungeon_brick_wall), true)));
        for (int y = 2; y < 7; y++) {
            tiles.push_back(std::make_shared<Tile>(Tile(Vector2(x, y), get_texture(Textures::tile_dungeon_brick_floor), false)));
        }
    }
}

std::unordered_map<int, std::shared_ptr<std::vector<std::shared_ptr<Connection>>>> connections;

static std::mt19937 floor_seed_generator;

static std::unordered_map<int, int> floor_seeds;

static int max_floor_connection_gen = 0;

void set_randomizer(std::mt19937 generator) {
    floor_seed_generator = generator;
}

void generate_connections(int floor_number) {
    floor_seeds[floor_number] = floor_seed_generator();

    if (connections.find(floor_number) == connections.end()) {
        connections[floor_number] = std::make_shared<std::vector<std::shared_ptr<Connection>>>();
    }

    if (floor_number - 1 > max_floor_connection_gen) {
        generate_connections(floor_number - 1);
    }

    if (floor_number == 1) {
        connections[1]->push_back(
            std::make_shared<Connection>(
                Connection(0, Vector2(0, 0), 1, Vector2(0, 0), ConnectionType::dungeon_exit
                )
            )
        );
    }

    // TODO - Connection generator code
}

std::shared_ptr<Floor> load_floor(int floor_number) {
    if (floor_number > max_floor_connection_gen) {
        generate_connections(floor_number);
    }

    Floor floor;
    floor.floor = floor_number;
    floor.generator = std::mt19937(floor_seeds[floor_number]);

    Room center;
    center.gen_debug();

    floor.rooms.push_back(std::make_shared<Room>(center));

    return std::make_shared<Floor>(floor);
}


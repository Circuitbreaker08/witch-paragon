#include <raylib.h>
#include <iostream>

#include "../../include/assets/texture_list.hpp"

#include "../../include/assets/assets.hpp"

static Texture2D loaded[(int) Textures::count];

Texture2D &get_texture(Textures name) {
    return loaded[(int) name];
}

void load_textures() {
    for (int texture_num = 0; texture_num < (int) Textures::count; texture_num++) {
        loaded[texture_num] = LoadTexture(
            (
                "../assets/sprites/" + get_texture_string((Textures) texture_num)
            ).c_str()
        );
    }
}

void free_textures() {
    for (Texture2D &texture : loaded) {
        UnloadTexture(texture);
    }
}
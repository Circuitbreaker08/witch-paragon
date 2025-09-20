#ifndef WITCH_ASSETS
#define WITCH_ASSETS

#include "raylib.h"
#include <string>

#include "texture_list.hpp"

Texture2D &get_texture(Textures name);

void load_textures();

void free_textures();

#endif
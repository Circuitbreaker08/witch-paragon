#ifndef WITCH_UI
#define WITCH_UI

enum struct Scene {
    title,
    settings,
    character_select,
    game
};

void set_scene(Scene change);

void ui_tick();

void ui_draw();

#endif
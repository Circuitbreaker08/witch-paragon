#include <iostream>
#include <raylib.h>
#include <memory>

#include "../include/assets/assets.hpp"
#include "../include/gamemanager.hpp"
#include "../include/savedata.hpp"
#include "../include/ui.hpp"

//#define V_SCREEN_W 640
//#define V_SCREEN_H 360

int main() {
    SetTraceLogLevel(LOG_ERROR);
    InitWindow(get_screen_size().first, get_screen_size().second, "Witch Paragon");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    load_textures();
    
    Camera2D camera {0};
    camera.zoom = 3;
    camera.offset = Vector2(get_screen_size().first / 2, get_screen_size().second / 2);
    camera.target = Vector2(0, 0);

    set_scene(Scene::title);

    while (!WindowShouldClose())
    {
        ui_tick();
        game_tick();
        camera.target = witch.collision.position;

        BeginMode2D(camera);

            ClearBackground(BLACK);
            game_draw();
            
        EndMode2D();
        BeginDrawing();

            ui_draw();

        EndDrawing();
    }

    free_textures();
    CloseWindow();

    return 0;
}
#include <vector>
#include <iostream>
#include <memory>
#include <functional>

#include "../include/assets/texture_list.hpp"
#include "../include/assets/assets.hpp"
#include "../include/gamemanager.hpp"

#include "../include/ui.hpp"

struct Button {
    const Rectangle hitbox;
    const Texture2D &texture;
    const std::function<void()> execute;

    Button(Rectangle hitbox, Texture2D &texture, std::function<void()> execute) : hitbox(hitbox), texture(texture), execute(execute) {};

    void draw() {
        DrawTexture(texture, hitbox.x, hitbox.y, WHITE);
    }
};

static std::vector<std::shared_ptr<Button>> buttons;

static Scene scene;

void set_scene(const Scene change) {
    scene = change;
    switch (change) {
        case Scene::title:
        buttons = {
            std::make_shared<Button>(Button {
                Rectangle{320 - 16, 180 - 16, 32, 32},
                get_texture(Textures::ui_play),
                start_singleplayer
            })
        };
        break;
    }
}

void ui_tick() {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mouse_pos = GetMousePosition();
        for (std::shared_ptr<Button> button : buttons) {
            if (CheckCollisionPointRec(mouse_pos, button->hitbox)) {
                button->execute();
            }
        }
    }
}

void ui_draw() {
    for (std::shared_ptr<Button> button : buttons) {
        button->draw();
    }
}
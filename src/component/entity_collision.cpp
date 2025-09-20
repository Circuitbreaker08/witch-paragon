#include <memory>
#include <raylib.h>

#include "../../include/mapgen.hpp"
#include "../../include/gamemanager.hpp"

#include "../../include/component/entity_collision.hpp"

/*
void EntityCollision::move(int dx, int dy) {
    int move_x = 1;
    int move_y = 1;

    for (std::shared_ptr<Room> room : current_floor->rooms) {
        if (CheckCollisionRecs(room->boundbox, Rectangle(position.x + 8, position.y + 8, 16, 16))) {
            for (std::shared_ptr<Tile> tile : room->tiles) {
                if (tile->is_solid && CheckCollisionRecs(Rectangle(tile->position.x, tile->position.y, 32, 32), Rectangle(position.x + dx + 8, position.y + 8, 16, 16))) {
                    move_x = 0;
                }
                if (tile->is_solid && CheckCollisionRecs(Rectangle(tile->position.x, tile->position.y, 32, 32), Rectangle(position.x + 8, position.y + dy + 8, 16, 16))) {
                    move_y = 0;
                }
            }
        }
    }
    position = Vector2(position.x + dx * move_x, position.y + dy * move_y);
}
*/
/*
void EntityCollision::move(int dx, int dy) {
    position = Vector2(position.x + dx, position.y + dy);

    for (std::shared_ptr<Room> room : current_floor->rooms) {
        if (CheckCollisionRecs(room->boundbox, Rectangle(position.x + 8, position.y + 8, 16, 16))) {
            for (std::shared_ptr<Tile> tile : room->tiles) {
                if (tile->is_solid) {continue;}
                Rectangle intersection = GetCollisionRec(
                    Rectangle(position.x + hitbox.x, position.y + hitbox.y, hitbox.width, hitbox.height),
                    Rectangle(tile->position.x, tile->position.y, 32, 32)
                );
                if (intersection.width == 0 && intersection.height == 0) {
                    break;
                } else if (intersection.width > intersection.height) {
                    position = Vector2(position.x - intersection.width, position.y);
                } else {
                    position = Vector2(position.x, position.y - intersection.height);
                }
            }
        }
    }
}
*/
/*
void EntityCollision::move(int dx, int dy) {
    position = Vector2(position.x + dx, position.y + dy);

    for (std::shared_ptr<Room> room : current_floor->rooms) {
        if (CheckCollisionRecs(room->boundbox, Rectangle(position.x + 8, position.y + 8, 16, 16))) {
            for (std::shared_ptr<Tile> tile : room->tiles) {
                Rectangle intersection = GetCollisionRec(
                    Rectangle(position.x + hitbox.x, position.y + hitbox.y, hitbox.width, hitbox.height),
                    Rectangle(tile->position.x, tile->position.y, 32, 32)
                );
                if ((intersection.height > 0 || intersection.height > 0) && tile->is_solid) {
                    position = Vector2(position.x - dx, position.y - dy);
                    goto move_forbidden;
                }
            }
        }
    }
    move_forbidden:
}
*/

void EntityCollision::move(int dx, int dy) {
    position = Vector2(position.x + dx, position.y);

    for (std::shared_ptr<Room> room : current_floor->rooms) {
        if (CheckCollisionRecs(room->boundbox, Rectangle(position.x + hitbox.x, position.y + hitbox.y, hitbox.width, hitbox.height))) {
            for (std::shared_ptr<Tile> tile : room->tiles) {
                Rectangle intersection = GetCollisionRec(
                    Rectangle(position.x + hitbox.x, position.y + hitbox.y, hitbox.width, hitbox.height),
                    Rectangle(tile->position.x, tile->position.y, 32, 32)
                );
                if ((intersection.height > 0 || intersection.height > 0) && tile->is_solid) {
                    position = Vector2(position.x - dx, position.y);
                    goto move_x_forbidden;
                }
            }
        }
    }
    move_x_forbidden:

    position = Vector2(position.x, position.y + dy);

    for (std::shared_ptr<Room> room : current_floor->rooms) {
        if (CheckCollisionRecs(room->boundbox, Rectangle(position.x + 8, position.y + 8, 16, 16))) {
            for (std::shared_ptr<Tile> tile : room->tiles) {
                Rectangle intersection = GetCollisionRec(
                    Rectangle(position.x + hitbox.x, position.y + hitbox.y, hitbox.width, hitbox.height),
                    Rectangle(tile->position.x, tile->position.y, 32, 32)
                );
                if ((intersection.height > 0 || intersection.height > 0) && tile->is_solid) {
                    position = Vector2(position.x, position.y - dy);
                    goto move_y_forbidden;
                }
            }
        }
    }
    move_y_forbidden:
}
#include "raylib.h"
#include "config.h"
#include "rooms.h"

void InitRoom(Room *room, Vector2 origin) {
        room->origin = origin;
        for (int y = 0; y < ROOM_HEIGHT; y++) {
                for (int x = 0; x < ROOM_WIDTH; x++) {
                        bool on_border = (
                                y == 0 ||
                                x == 0 ||
                                y == ROOM_HEIGHT - 1 ||
                                x == ROOM_WIDTH - 1
                        );

                        room->tiles[x][y].x = x;
                        room->tiles[x][y].y = y;

                        if (on_border) {
                                room->tiles[x][y].type = TILE_WALL;
                        } else {
                                room->tiles[x][y].type = TILE_FLOOR;
                        }
                }
        }
}

void DrawRoom(const Room *room, int gap) {
        for (int x = 0; x < ROOM_WIDTH; x++) {
                for (int y = 0; y < ROOM_HEIGHT; y++) {
                        Tile tile = room->tiles[x][y];
                        Color color = MAGENTA;

                        switch (tile.type) {
                                case TILE_FLOOR:
                                        color = LIGHTGRAY;
                                        break;
                                case TILE_WALL:
                                        color = DARKGRAY;
                                        break;
                                case TILE_CEILING:
                                        color = GRAY;
                                        break;
                                case TILE_PROP:
                                        color = GREEN;
                                        break;
                        }

                        int tx = x * (TILE_SIZE + gap);
                        int ty = y * (TILE_SIZE + gap);

                        DrawRectangle(tx, ty, TILE_SIZE, TILE_SIZE, color);
                }
        }
}

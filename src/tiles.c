#include "raylib.h"
#include "tiles.h"
#include "rooms.h"
#include "config.h"

void SetTileType(Room *room, int x, int y, TileType type) {
        if (x < 0 || x >= room->width ||
                        y < 0 || y >= room->height) {
                return;
        }
        room->tiles[x][y].type = type;
}

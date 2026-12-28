#include "raylib.h"
#include "tiles.h"
#include "rooms.h"
#include "config.h"

void SetTileType(Room *room, int x, int y, TileType type) {
        if (x < 0 || x >= ROOM_WIDTH ||
                        y < 0 || y >= ROOM_HEIGHT) {
                return;
        }
        room->tiles[x][y].type = type;
}

#ifndef TILE_H
#define TILE_H

#include "raylib.h"
#include "config.h"

typedef enum TileType {
        TILE_FLOOR,
        TILE_WALL,
        TILE_CEILING,
        TILE_PROP 
} TileType;

typedef struct Tile {
        int x; // grid coords, not actual position
        int y; // same as ^
        TileType type;
} Tile;

typedef struct Room {
        Tile tiles[ROOM_WIDTH][ROOM_HEIGHT];
} Room;

void SetTileType(Room *room, int x, int y, TileType type);
void InitRoom(Room *room);
void DrawRoom(Room *room, int gap);
#endif

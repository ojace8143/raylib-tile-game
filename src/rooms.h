#ifndef ROOMS_H
#define ROOMS_H

#include "tiles.h"
#include "raylib.h"
#include "raymath.h"

struct Room {
        Tile tiles[ROOM_WIDTH][ROOM_HEIGHT];
        int width;
        int height;
        Vector2 origin;
};

typedef struct RoomConnection {
        int from;
        int to;
        int dir;
        int edge_tile;
} RoomConnection;

typedef struct RoomWorld {
        Room *rooms;
        int count;
        int capacity;
        RoomConnection *connections;
        int connection_count;
        int connection_capacity;
} RoomWorld;

void InitRoom(Room *room, Vector2 origin, int width, int height);
void DrawRoom(const Room *room, int gap);
void RoomConnect(RoomWorld *world, int from_index, int to_index, int dir, int edge_tile);
void GenerateWorld(RoomWorld *world);
void DrawWorld(const RoomWorld *world, int gap);
void FreeWorld(RoomWorld *world);

#endif

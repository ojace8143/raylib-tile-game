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

typedef struct RoomWorld {
        Room *rooms;
        int count;
        int capacity;
} RoomWorld;

void InitRoom(Room *room, Vector2 origin, int width, int height);
void DrawRoom(const Room *room, int gap);
void GenerateWorld(RoomWorld *world);
void DrawWorld(const RoomWorld *world, int gap);
void FreeWorld(RoomWorld *world);

#endif

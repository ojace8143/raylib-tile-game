#ifndef ROOMS_H
#define ROOMS_H

#include "tiles.h"
#include "raylib.h"
#include "raymath.h"

struct Room {
        Tile tiles[ROOM_WIDTH][ROOM_HEIGHT];
        Vector2 origin;
};

void InitRoom(Room *room, Vector2 origin);
void DrawRoom(const Room *room, int gap);
void GenerateRoom(Vector2 origin);

#endif

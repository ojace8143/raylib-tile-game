#include "raylib.h"
#include "config.h"

#include "tiles.h"
#include "rooms.h"

int main(void) {
        InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
        SetTargetFPS(60);

        Room room;
        InitRoom(&room);
        SetTileType(&room, 5, 8, TILE_CEILING);

        while (!WindowShouldClose()) {
        BeginDrawing();
                ClearBackground(SKYBLUE);
                DrawRoom(&room, TILE_GAP);
        EndDrawing();
        }

        CloseWindow();
        return 0;
}

#include "raylib.h"
#include "config.h"

#include "tiles.h"

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(60);

    Room room;
    InitRoom(&room);

    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(SKYBLUE);
            DrawRoom(&room, TILE_GAP);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

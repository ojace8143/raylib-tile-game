#include "raylib.h"
#include "config.h"

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(SKYBLUE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

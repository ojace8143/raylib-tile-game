#include "raylib.h"
#include "config.h"

#include "tiles.h"
#include "rooms.h"
#include "camera.h"

int main(void) {
        InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
        SetTargetFPS(60);

        RoomWorld world;
        GenerateWorld(&world);

        Cam cam;
        InitCam(&cam);

        while (!WindowShouldClose()) {
                Vector2 room_center = {
                        world.rooms[0].origin.x + (ROOM_WIDTH * (TILE_SIZE + TILE_GAP)) / 2.0f,
                        world.rooms[0].origin.y + (ROOM_HEIGHT * (TILE_SIZE + TILE_GAP)) / 2.0f
                };
                UpdateCam(&cam, room_center, GetFrameTime());

                BeginDrawing();
                        ClearBackground(SKYBLUE);
                        BeginMode2D(cam.camera);
                                DrawWorld(&world, TILE_GAP);
                        EndMode2D();
                EndDrawing();
        }

        FreeWorld(&world);
        CloseWindow();
        return 0;
}

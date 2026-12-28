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
        cam.camera.target = GetRoomCenter(&world.rooms[0]);
        cam.target = cam.camera.target;

        while (!WindowShouldClose()) {
                HandleCamInput(&cam, &world);
                UpdateCam(&cam, cam.target, GetFrameTime());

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

#include "raylib.h"
#include "config.h"

#include "tiles.h"
#include "rooms.h"
#include "camera.h"

int main(void) {
        InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
        SetTargetFPS(60);

        Room room;
        InitRoom(&room, (Vector2){ 0.0f, 0.0f });
        SetTileType(&room, 5, 8, TILE_CEILING);

        Cam cam;
        InitCam(&cam);

        while (!WindowShouldClose()) {
                Vector2 room_center = {
                        room.origin.x + (ROOM_WIDTH * (TILE_SIZE + TILE_GAP)) / 2.0f,
                        room.origin.y + (ROOM_HEIGHT * (TILE_SIZE + TILE_GAP)) / 2.0f
                };
                UpdateCam(&cam, room_center, GetFrameTime());

                BeginDrawing();
                        ClearBackground(SKYBLUE);
                        BeginMode2D(cam.camera);
                                DrawRoom(&room, TILE_GAP);
                        EndMode2D();
                EndDrawing();
        }

        CloseWindow();
        return 0;
}

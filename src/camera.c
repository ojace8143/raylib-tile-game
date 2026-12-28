#include <math.h>

#include "camera.h"

void InitCam(Cam *cam) {
        cam->camera.offset = (Vector2){
                SCREEN_WIDTH / 2.0f,
                SCREEN_HEIGHT / 2.0f
        };
        cam->camera.target = (Vector2){ 0.0f, 0.0f };
        cam->camera.rotation = 0.0f;
        cam->camera.zoom = CAMERA_DEFAULT_ZOOM;

        cam->target = (Vector2){ 0.0f, 0.0f };
        cam->zoom = CAMERA_DEFAULT_ZOOM;
        cam->current_room = 0;
}

void UpdateCam(Cam *cam, Vector2 target, float dt) {
        if (dt > 0.1f) {
                dt = 0.1f;
        }

        float blend = 1.0f - expf(-CAMERA_SMOOTH_SPEED * dt);

        cam->target = target;
        cam->camera.target = Vector2Lerp(cam->camera.target, cam->target, blend);
        cam->camera.zoom += (cam->zoom - cam->camera.zoom) * blend;

        if (cam->camera.zoom < CAMERA_MIN_ZOOM) {
                cam->camera.zoom = CAMERA_MIN_ZOOM;
        }
        if (cam->camera.zoom > CAMERA_MAX_ZOOM) {
                cam->camera.zoom = CAMERA_MAX_ZOOM;
        }
}

void HandleCamInput(Cam *cam, const RoomWorld *world) {
        int dir = -1;

        if (IsKeyPressed(KEY_H)) {
                dir = ROOM_DIR_LEFT;
        } else if (IsKeyPressed(KEY_J)) {
                dir = ROOM_DIR_DOWN;
        } else if (IsKeyPressed(KEY_K)) {
                dir = ROOM_DIR_UP;
        } else if (IsKeyPressed(KEY_L)) {
                dir = ROOM_DIR_RIGHT;
        }

        if (dir < 0) {
                return;
        }

        int next_room = FindRoomNeighbor(world, cam->current_room, dir);
        if (next_room < 0) {
                return;
        }

        cam->current_room = next_room;
        cam->target = GetRoomCenter(&world->rooms[next_room]);
}

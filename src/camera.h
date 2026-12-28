#ifndef CAMERA_H
#define CAMERA_H

#include "raylib.h"
#include "raymath.h"
#include "config.h"
#include "rooms.h"

typedef struct Cam {
        Camera2D camera;
        Vector2 target;
        float zoom;
        int current_room;
} Cam;

void InitCam(Cam *cam);
void UpdateCam(Cam *cam, Vector2 target, float dt);
void HandleCamInput(Cam *cam, const RoomWorld *world);

#endif

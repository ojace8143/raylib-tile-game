#ifndef CAMERA_H
#define CAMERA_H

#include "raylib.h"
#include "raymath.h"
#include "config.h"

typedef struct Cam {
        Camera2D camera;
        Vector2 target;
        float zoom;
} Cam;

void InitCam(Cam *cam);
void UpdateCam(Cam *cam, Vector2 target, float dt);

#endif

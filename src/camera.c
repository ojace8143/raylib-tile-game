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

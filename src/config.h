#ifndef CONFIG_H
#define CONFIG_H

// screen
#define SCREEN_WIDTH  800
#define SCREEN_HEIGHT 450
#define WINDOW_TITLE  "raylib project"

// starting room 
#define ROOM_HEIGHT 24
#define ROOM_WIDTH 32

// tiles
#define TILE_SIZE 16
#define TILE_GAP 2

// room generation
#define START_ROOM_COUNT 10
#define ROOM_MIN_WIDTH 10
#define ROOM_MAX_WIDTH 24
#define ROOM_MIN_HEIGHT 8
#define ROOM_MAX_HEIGHT 20

// camera
#define CAMERA_DEFAULT_ZOOM 0.3f
#define CAMERA_MIN_ZOOM 0.5f
#define CAMERA_MAX_ZOOM 2.0f
#define CAMERA_SMOOTH_SPEED 8.0f

#endif

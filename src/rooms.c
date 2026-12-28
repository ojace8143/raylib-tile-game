#include <stdlib.h>

#include "raylib.h"
#include "config.h"
#include "rooms.h"

static float RoomPitch(void) {
        return TILE_SIZE + TILE_GAP;
}

static float RoomMinSeparation(void) {
        return TILE_SIZE + 2 * TILE_GAP;
}

static float RoomRight(const Room *room) {
        return room->origin.x + (room->width - 1) * RoomPitch() + TILE_SIZE;
}

static float RoomBottom(const Room *room) {
        return room->origin.y + (room->height - 1) * RoomPitch() + TILE_SIZE;
}

static bool OverlapsExisting(const RoomWorld *world, Vector2 origin, int width, int height) {
        float pitch = RoomPitch();
        float min_sep = RoomMinSeparation();
        float right = origin.x + (width - 1) * pitch + TILE_SIZE;
        float bottom = origin.y + (height - 1) * pitch + TILE_SIZE;

        for (int i = 0; i < world->count; i++) {
                const Room *other = &world->rooms[i];
                float other_right = RoomRight(other);
                float other_bottom = RoomBottom(other);

                bool separated = (
                        right + min_sep <= other->origin.x ||
                        other_right + min_sep <= origin.x ||
                        bottom + min_sep <= other->origin.y ||
                        other_bottom + min_sep <= origin.y
                );

                if (!separated) {
                        return true;
                }
        }
        return false;
}

static bool AddRoom(RoomWorld *world, Vector2 origin, int width, int height) {
        if (world->count >= world->capacity) {
                int new_capacity = world->capacity == 0 ? 8 : world->capacity * 2;
                Room *new_rooms = realloc(world->rooms, new_capacity * sizeof(Room));
                if (new_rooms == NULL) {
                        return false;
                }
                world->rooms = new_rooms;
                world->capacity = new_capacity;
        }

        Room *room = &world->rooms[world->count++];
        InitRoom(room, origin, width, height);
        return true;
}

static int ChooseEdgeTile(int edge_length) {
        int min = edge_length / 3;
        int max = edge_length - edge_length / 3 - 1;

        if (max < min) {
                max = min;
        }
        return GetRandomValue(min, max);
}

static Vector2 PlaceNeighborOrigin(const Room *parent, int dir, int edge_tile,
                int new_width, int new_height) {
        float pitch = RoomPitch();
        float tile_center = TILE_SIZE / 2.0f;
        float child_span_x = (new_width - 1) * pitch + TILE_SIZE;
        float child_span_y = (new_height - 1) * pitch + TILE_SIZE;
        float edge_tile_center_y = parent->origin.y + edge_tile * pitch + tile_center;
        float edge_tile_center_x = parent->origin.x + edge_tile * pitch + tile_center;

        if (dir == 0) {
                return (Vector2){
                        parent->origin.x + (parent->width + 1) * pitch,
                        edge_tile_center_y - child_span_y / 2.0f
                };
        }
        if (dir == 1) {
                return (Vector2){
                        parent->origin.x - (new_width + 1) * pitch,
                        edge_tile_center_y - child_span_y / 2.0f
                };
        }
        if (dir == 2) {
                return (Vector2){
                        edge_tile_center_x - child_span_x / 2.0f,
                        parent->origin.y + (parent->height + 1) * pitch
                };
        }
        return (Vector2){
                edge_tile_center_x - child_span_x / 2.0f,
                parent->origin.y - (new_height + 1) * pitch
        };
}

void InitRoom(Room *room, Vector2 origin, int width, int height) {
        room->origin = origin;
        room->width = width;
        room->height = height;

        for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                        bool on_border = (
                                y == 0 ||
                                x == 0 ||
                                y == height - 1 ||
                                x == width - 1
                        );

                        room->tiles[x][y].x = x;
                        room->tiles[x][y].y = y;

                        if (on_border) {
                                room->tiles[x][y].type = TILE_WALL;
                        } else {
                                room->tiles[x][y].type = TILE_FLOOR;
                        }
                }
        }
}

void DrawRoom(const Room *room, int gap) {
        for (int x = 0; x < room->width; x++) {
                for (int y = 0; y < room->height; y++) {
                        Tile tile = room->tiles[x][y];
                        Color color = MAGENTA;

                        switch (tile.type) {
                                case TILE_FLOOR:
                                        color = LIGHTGRAY;
                                        break;
                                case TILE_WALL:
                                        color = DARKGRAY;
                                        break;
                                case TILE_CEILING:
                                        color = GRAY;
                                        break;
                                case TILE_PROP:
                                        color = GREEN;
                                        break;
                        }

                        int tx = (int)room->origin.x + x * (TILE_SIZE + gap);
                        int ty = (int)room->origin.y + y * (TILE_SIZE + gap);

                        DrawRectangle(tx, ty, TILE_SIZE, TILE_SIZE, color);
                }
        }
}

void GenerateWorld(RoomWorld *world) {
        world->rooms = NULL;
        world->count = 0;
        world->capacity = 0;

        if (!AddRoom(world, (Vector2){ 0.0f, 0.0f }, ROOM_WIDTH, ROOM_HEIGHT)) {
                return;
        }

        int attempts = 0;
        int max_attempts = START_ROOM_COUNT * 100;

        while (world->count < START_ROOM_COUNT && attempts < max_attempts) {
                attempts++;

                int parent_index = GetRandomValue(0, world->count - 1);
                int start_dir = GetRandomValue(0, 3);

                for (int i = 0; i < 4; i++) {
                        int dir = (start_dir + i) % 4;
                        int new_width = GetRandomValue(ROOM_MIN_WIDTH, ROOM_MAX_WIDTH);
                        int new_height = GetRandomValue(ROOM_MIN_HEIGHT, ROOM_MAX_HEIGHT);
                        const Room *parent = &world->rooms[parent_index];

                        int edge_length = (dir == 0 || dir == 1) ? parent->height : parent->width;
                        int edge_tile = ChooseEdgeTile(edge_length);
                        Vector2 origin = PlaceNeighborOrigin(parent, dir, edge_tile, new_width, new_height);

                        if (OverlapsExisting(world, origin, new_width, new_height)) {
                                continue;
                        }

                        AddRoom(world, origin, new_width, new_height);
                        break;
                }
        }
}

void DrawWorld(const RoomWorld *world, int gap) {
        for (int i = 0; i < world->count; i++) {
                DrawRoom(&world->rooms[i], gap);
        }
}

void FreeWorld(RoomWorld *world) {
        free(world->rooms);
        world->rooms = NULL;
        world->count = 0;
        world->capacity = 0;
}

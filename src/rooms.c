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

static int ChildOpeningTile(const Room *child, int dir) {
        if (dir == 0 || dir == 1) {
                return child->height / 2;
        }
        return child->width / 2;
}

static Vector2 PlaceNeighborOrigin(const Room *parent, int dir, int edge_tile,
                int new_width, int new_height) {
        float pitch = RoomPitch();
        float child_center_y = (new_height / 2) * pitch;
        float child_center_x = (new_width / 2) * pitch;
        float parent_tile_y = edge_tile * pitch;
        float parent_tile_x = edge_tile * pitch;

        if (dir == 0) {
                return (Vector2){
                        parent->origin.x + (parent->width + 1) * pitch,
                        parent->origin.y + parent_tile_y - child_center_y
                };
        }
        if (dir == 1) {
                return (Vector2){
                        parent->origin.x - (new_width + 1) * pitch,
                        parent->origin.y + parent_tile_y - child_center_y
                };
        }
        if (dir == 2) {
                return (Vector2){
                        parent->origin.x + parent_tile_x - child_center_x,
                        parent->origin.y + (parent->height + 1) * pitch
                };
        }
        return (Vector2){
                parent->origin.x + parent_tile_x - child_center_x,
                parent->origin.y - (new_height + 1) * pitch
        };
}

static void SetOpening(Room *room, int dir, int tile, bool is_child) {
        int x;
        int y;

        if (is_child) {
                tile = ChildOpeningTile(room, dir);
        }

        if (dir == 0) {
                x = is_child ? 0 : room->width - 1;
                y = tile;
        } else if (dir == 1) {
                x = is_child ? room->width - 1 : 0;
                y = tile;
        } else if (dir == 2) {
                x = tile;
                y = is_child ? 0 : room->height - 1;
        } else {
                x = tile;
                y = is_child ? room->height - 1 : 0;
        }

        SetTileType(room, x, y, TILE_FLOOR);
}

static bool AddConnection(RoomWorld *world, RoomConnection connection) {
        if (world->connection_count >= world->connection_capacity) {
                int new_capacity = world->connection_capacity == 0 ? 8 : world->connection_capacity * 2;
                RoomConnection *new_connections = realloc(
                                world->connections,
                                new_capacity * sizeof(RoomConnection));
                if (new_connections == NULL) {
                        return false;
                }
                world->connections = new_connections;
                world->connection_capacity = new_capacity;
        }

        world->connections[world->connection_count++] = connection;
        return true;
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

Vector2 GetRoomCenter(const Room *room) {
        float pitch = RoomPitch();
        float width_px = (room->width - 1) * pitch + TILE_SIZE;
        float height_px = (room->height - 1) * pitch + TILE_SIZE;

        return (Vector2){
                room->origin.x + width_px / 2.0f,
                room->origin.y + height_px / 2.0f
        };
}

static int OppositeDirection(int dir) {
        if (dir == ROOM_DIR_RIGHT) {
                return ROOM_DIR_LEFT;
        }
        if (dir == ROOM_DIR_LEFT) {
                return ROOM_DIR_RIGHT;
        }
        if (dir == ROOM_DIR_DOWN) {
                return ROOM_DIR_UP;
        }
        return ROOM_DIR_DOWN;
}

int FindRoomNeighbor(const RoomWorld *world, int room_index, int dir) {
        for (int i = 0; i < world->connection_count; i++) {
                const RoomConnection *connection = &world->connections[i];

                if (connection->from == room_index && connection->dir == dir) {
                        return connection->to;
                }
                if (connection->to == room_index && connection->dir == OppositeDirection(dir)) {
                        return connection->from;
                }
        }
        return -1;
}

void RoomConnect(RoomWorld *world, int from_index, int to_index, int dir, int edge_tile) {
        if (from_index < 0 || from_index >= world->count ||
                        to_index < 0 || to_index >= world->count) {
                return;
        }

        Room *from = &world->rooms[from_index];
        Room *to = &world->rooms[to_index];

        SetOpening(from, dir, edge_tile, false);
        SetOpening(to, dir, edge_tile, true);
        AddConnection(world, (RoomConnection){
                .from = from_index,
                .to = to_index,
                .dir = dir,
                .edge_tile = edge_tile
        });
}

void GenerateWorld(RoomWorld *world) {
        world->rooms = NULL;
        world->count = 0;
        world->capacity = 0;
        world->connections = NULL;
        world->connection_count = 0;
        world->connection_capacity = 0;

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

                        if (!AddRoom(world, origin, new_width, new_height)) {
                                break;
                        }
                        int child_index = world->count - 1;
                        RoomConnect(world, parent_index, child_index, dir, edge_tile);
                        break;
                }
        }
}

void DrawWorld(const RoomWorld *world, int gap) {
        float pitch = TILE_SIZE + gap;

        for (int i = 0; i < world->connection_count; i++) {
                const RoomConnection *connection = &world->connections[i];
                const Room *from = &world->rooms[connection->from];
                float gx;
                float gy;

                if (connection->dir == 0) {
                        gx = from->origin.x + from->width * pitch;
                        gy = from->origin.y + connection->edge_tile * pitch;
                } else if (connection->dir == 1) {
                        gx = from->origin.x - pitch;
                        gy = from->origin.y + connection->edge_tile * pitch;
                } else if (connection->dir == 2) {
                        gx = from->origin.x + connection->edge_tile * pitch;
                        gy = from->origin.y + from->height * pitch;
                } else {
                        gx = from->origin.x + connection->edge_tile * pitch;
                        gy = from->origin.y - pitch;
                }

                if (connection->dir == 0 || connection->dir == 1) {
                        DrawRectangle((int)gx, (int)(gy - pitch), TILE_SIZE, TILE_SIZE, DARKGRAY);
                        DrawRectangle((int)gx, (int)gy, TILE_SIZE, TILE_SIZE, LIGHTGRAY);
                        DrawRectangle((int)gx, (int)(gy + pitch), TILE_SIZE, TILE_SIZE, DARKGRAY);
                } else {
                        DrawRectangle((int)(gx - pitch), (int)gy, TILE_SIZE, TILE_SIZE, DARKGRAY);
                        DrawRectangle((int)gx, (int)gy, TILE_SIZE, TILE_SIZE, LIGHTGRAY);
                        DrawRectangle((int)(gx + pitch), (int)gy, TILE_SIZE, TILE_SIZE, DARKGRAY);
                }
        }

        for (int i = 0; i < world->count; i++) {
                DrawRoom(&world->rooms[i], gap);
        }
}

void FreeWorld(RoomWorld *world) {
        free(world->rooms);
        free(world->connections);
        world->rooms = NULL;
        world->count = 0;
        world->capacity = 0;
        world->connections = NULL;
        world->connection_count = 0;
        world->connection_capacity = 0;
}

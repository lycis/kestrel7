#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#define MAX_EXIT_SIZE 6
#define ITEM_CARRIED -1
#define ITEM_NOT_IN_GAME -2
#define MAX_DETAIL_KEYS 10
#define MAX_DETAILS_PER_ROOM 1024

typedef struct Exit {
    const char *direction;
    int to_room_id;
} Exit;

typedef struct Detail {
    const char *keys[MAX_DETAIL_KEYS];
    int key_count;
    const char *description;
} Detail;

typedef struct Room {
    int id;
    const char *name;
    const char *description;
    Exit exits[MAX_EXIT_SIZE];  // North, East, South, West, Up, Down
    Detail details[MAX_DETAILS_PER_ROOM];
    bool (*cmd_handler)(const char *cmd);
} Room;

typedef struct Item {
    int id;
    const char *name;
    const char *description;
    int location_room_id;  // -1 if carried by player, -2 if not in game
    const char *alias[10];
} Item;

extern Item items[];

void typewriter_u8(const char *u8, double cps);

#endif  // GAME_H

#include <stddef.h>

#include "hallway.h"

Room hallway_room = {
    .id = 1,
    .name = "Hallway",
    .description = "You are in a long hallway.",
    .exits = {
        {.direction = "WEST", .to_room_id = 0},
        {.direction = "SOUTH", .to_room_id = 2},
        {0},
        {0},
        {0},
        {0},
    },
    .cmd_handler = NULL,
};

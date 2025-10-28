#include <stddef.h>

#include "engine_room.h"

Room engine_room = {
    .id = 2,
    .name = "Engine Room",
    .description = "You are in the engine room.",
    .exits = {
        {.direction = "NORTH", .to_room_id = 1},
        {0},
        {0},
        {0},
        {0},
        {0},
    },
    .cmd_handler = NULL,
};

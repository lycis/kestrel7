#include <stdlib.h>
#include <string.h>

extern double output_speed_regular;

#ifdef DEBUG
#include <stdio.h>
#endif

#include "crew_quarters.h"

bool rh_crew_quarters(const char *cmd) {
#ifdef DEBUG
    printf("DEBUG: In Crew Quarters room handler with command: %s\n", cmd);
#endif

    if (strncmp(cmd, "SLEEP", 5) == 0) {
        typewriter_u8("You lie down on your bunk and close your eyes for a moment. You feel rested.\n", output_speed_regular);
        return true;
    } else if (strncmp(cmd, "SEARCH BUNK", 9) == 0 || strncmp(cmd, "SEARCH BUNKS", 13) == 0) {
        typewriter_u8("You search your bunk and find a wrench tucked under the pillow.\n", output_speed_regular);
        items[0].location_room_id = ITEM_CARRIED;
        return true;
    } else if (strncmp(cmd, "SEARCH", 6) == 0) {
        if (cmd[6] == 0) typewriter_u8("Where do you want to search?\n", output_speed_regular);
        else typewriter_u8("You cannot search there.\n", output_speed_regular);
        return true;
    }
    return false;
}

static const char ROOM_DESCR[] = {
#embed "../texts/r_0.txt"
, 0
};


Room crew_quarters_room = {
    .id = 0,
    .name = "Crew Quarters",
    .description = ROOM_DESCR,
    .exits = {
        {.direction = "EAST", .to_room_id = 1},
        {0},
        {0},
        {0},
        {0},
        {0},
    },
    .cmd_handler = rh_crew_quarters,
};

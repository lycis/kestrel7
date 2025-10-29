#include <stdlib.h>
#include <string.h>

extern double output_speed_regular;

#ifdef DEBUG
#include <stdio.h>
#endif

#include "crew_quarters.h"
#include "../rooms.h"
#include "../items.h"

bool rh_crew_quarters(const char *cmd) {
#ifdef DEBUG
    printf("DEBUG: In Crew Quarters room handler with command: %s\n", cmd);
#endif

    if (strncmp(cmd, "SLEEP", 5) == 0) {
        typewriter_u8("You lie down on your bunk and close your eyes for a moment. You feel rested.\n", output_speed_regular);
        return true;
    } else if (strncmp(cmd, "SEARCH BUNK", 9) == 0 || strncmp(cmd, "SEARCH BUNKS", 13) == 0) {
        typewriter_u8("You search your bunk and find a wrench tucked under the pillow.\n", output_speed_regular);
        items[IID_WRENCH].location_room_id = ITEM_CARRIED;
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

Room* create_crew_quarters_room() {
    Room *room = (Room *)malloc(sizeof(Room));
    room->id = 0;
    room->name = "Crew Quarters";
    room->description = ROOM_DESCR;
    room->exits[0] = (Exit){.direction = "EAST", .to_room_id = 1};
    for (int i = 1; i < MAX_EXIT_SIZE; ++i) {
        room->exits[i] = (Exit){0};
    }
    room->cmd_handler = rh_crew_quarters;

    add_detail(room, (Detail){
        .keys = {"BUNK", "BUNKS", "BED", "BEDROOM"},
        .key_count = 4,
        .description = "Your bunk is a small but comfortable sleeping area with a thin mattress, a pillow, and a blanket. It's neatly made."
    });
    return room;
}
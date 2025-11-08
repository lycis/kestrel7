#include <stdlib.h>
#include <string.h>

#include "crew_quarters.h"
#include "../rooms.h"
#include "../items.h"
#include "../utils.h"

bool rh_crew_quarters(const char *cmd) {
    debug_print("DEBUG: In Crew Quarters room handler with command: %s\n", cmd);

    if (strncmp(cmd, "SLEEP", 5) == 0) {
        typewriter("You lie down on your bunk and close your eyes for a moment. You feel rested.\n");
        return true;
    } else if (strncmp(cmd, "SEARCH BUNK", 9) == 0 || strncmp(cmd, "SEARCH BUNKS", 13) == 0) {
        if (items[IID_WRENCH].location_room_id != ITEM_NOT_IN_GAME) {
            typewriter("It seems like there is nothing more to find.\n");
            return true;
        }
        typewriter("You search your bunk and find a wrench tucked under the pillow.\n");
        items[IID_WRENCH].location_room_id = ITEM_CARRIED;
        return true;
    } else if (strncmp(cmd, "SEARCH", 6) == 0) {
        if (cmd[6] == 0) typewriter("Where do you want to search?\n");
        else typewriter("You cannot search there.\n");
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

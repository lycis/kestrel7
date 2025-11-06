#include <string.h>
#include "utils.h"
#include "items.h"
#include <stdio.h>

#include "rooms.h"
#include "rooms/crew_quarters.h"
#include "rooms/engine_room.h"
#include "rooms/hallway.h"
#include "parse_cmd.h"

unsigned int position = RID_CREW_QUARTERS; // Starting in Crew Quarters
Room *map[MAX_ROOMS_IN_GAME];


void load_rooms() {
    for(int i = 0; i < MAX_ROOMS_IN_GAME; ++i) {
        map[i] = nullptr; // mark all rooms as empty
    }
    map[RID_CREW_QUARTERS] = create_crew_quarters_room();
    map[RID_HALLWAY] = &hallway_room;
    map[RID_ENGINE_ROOM] = &engine_room;

    debug_print("DEBUG: Rooms loaded into map array\n");
    for(int i = 0; i < MAX_ROOMS_IN_GAME; ++i) {
        if (map[i] != nullptr) {
            debug_print("DEBUG: Room ID %d at map index %d\n", map[i]->id, i);
        }
    }
}

bool is_direction_in_current_room(const char *dir) {
    debug_print("DEBUG: Checking if direction '%s' is valid in room ID %d\n", dir, map[position]->id);

    Room *current_room = map[position];
    Exit *exits = current_room->exits;
    
    for(int i=0; i < MAX_EXIT_SIZE; ++i) {
        if (exits[i].direction == NULL) continue;
        char *cpy_dir = strdup(dir);
        to_uppercase(cpy_dir);
        char *cpy_exit_dir = strdup(exits[i].direction);
        to_uppercase(cpy_exit_dir);
        debug_print("DEBUG: Comparing '%s' with exit direction '%s'\n", cpy_dir, cpy_exit_dir);
        if (strcmp(cpy_dir, cpy_exit_dir) == 0) return true;
    }

    debug_print("DEBUG: Direction '%s' is NOT valid in room ID %d\n", dir, map[position]->id);
    return false;
}

void move_player_in_direction(const char *dir) {
    Room *current_room = map[position];
    Exit *exits = current_room->exits;
    for(int i=0; i < MAX_EXIT_SIZE; ++i) {
        if (exits[i].direction == NULL) continue;
        char *cpy_dir = strdup(dir);
        to_uppercase(cpy_dir);
        char *cpy_exit_dir = strdup(exits[i].direction);
        to_uppercase(cpy_exit_dir);
        if (strcmp(cpy_dir, cpy_exit_dir) == 0) {
            position = exits[i].to_room_id;
            Room *new_room = map[position];
            char buf[1024];
            snprintf(buf, sizeof(buf), "You move %s to the %s.\n", exits[i].direction, new_room->name);
            typewriter(buf);
            parse_and_execute_command("LOOK\n");
            return;
        }
    }
}

void show_room_description() {
    debug_print("DEBUG: Showing description for room ID %d\n", map[position]->id);

    Room *current_room = map[position];
    char buf[2048];
    snprintf(buf, sizeof(buf), "%s\n\n%s\n", current_room->name, current_room->description);
    typewriter(buf);

    // show items in the room
    char items_buf[256] = "You see: ";
    bool first_item = true;
    debug_print("DEBUG: Listing items in room ID %d\n", current_room->id);
    for (size_t i = 0; i < MAX_ITEMS_IN_GAME; ++i) {
        if(items[i].id < 0) continue;
        if (items[i].location_room_id == current_room->id) {
            if (!first_item) {
                strncat(items_buf, ", ", sizeof(items_buf) - strlen(items_buf) - 1);
            }
            strncat(items_buf, items[i].name, sizeof(items_buf) - strlen(items_buf) - 1);
            first_item = false;
        }
    }
    if (!first_item) {
        strncat(items_buf, "\n", sizeof(items_buf) - strlen(items_buf) - 1);
        typewriter(items_buf);
    }

    // show exits
    Exit *exits = current_room->exits;
    char exits_buf[256] = "Exits: ";
    bool first = true;
    debug_print("DEBUG: Listing exits for room ID %d\n", current_room->id);
    for(int i=0; i < MAX_EXIT_SIZE; ++i) {
        if (exits[i].direction == NULL) continue;
        if (!first) {
            strncat(exits_buf, ", ", sizeof(exits_buf) - strlen(exits_buf) - 1);
        }
        strncat(exits_buf, exits[i].direction, sizeof(exits_buf) - strlen(exits_buf) - 1);
        first = false; 
    }
    strncat(exits_buf, "\n", sizeof(exits_buf) - strlen(exits_buf) - 1);
    typewriter(exits_buf);
}

void add_detail(Room *room, Detail detail) {
    for (int i = 0; i < MAX_DETAIL_KEYS; ++i) {
        if (room->details[i].key_count == 0) {
            room->details[i] = detail;
            return;
        }
    }
}

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "parse_cmd.h"
#include "utils.h"
#include "items.h"
#include "rooms.h"

void show_inventory() {
    char inv_buf[2048] = "You are carrying: ";
        bool first_item = true;
        for (size_t i = 0; i < sizeof(items)/sizeof(items[0]); ++i) {
            if (items[i].location_room_id == ITEM_CARRIED) {
                if (!first_item) {
                    strncat(inv_buf, ", ", sizeof(inv_buf) - strlen(inv_buf) - 1);
                }
                strncat(inv_buf, items[i].name, sizeof(inv_buf) - strlen(inv_buf) - 1);
                first_item = false;
            }
        }
        if (first_item) {
            strncat(inv_buf, "nothing.\n", sizeof(inv_buf) - strlen(inv_buf) - 1);
        } else {
            strncat(inv_buf, "\n", sizeof(inv_buf) - strlen(inv_buf) - 1);
        }
        typewriter_u8(inv_buf, output_speed_regular);
}

bool examine_item(const char *item_name) {
    // check inventory first
    for (size_t i = 0; i < sizeof(items)/sizeof(items[0]); ++i) {
        if (items[i].location_room_id == ITEM_CARRIED && item_has_name(&items[i], item_name)) {
            char buf[1024];
            snprintf(buf, sizeof(buf), "%s\n", items[i].description);
            typewriter_u8(buf, output_speed_regular);
            return true;
        }
    }
    return false;
}

bool examine_room_detail(const char *detail_key) {
    Room *current_room = map[position];
    for (int i = 0; i < MAX_DETAILS_PER_ROOM; ++i) {
        Detail *detail = &current_room->details[i];
        if (detail->key_count == 0) continue; // empty detail slot
        for (int k = 0; k < detail->key_count; ++k) {
            if (strcmp(detail->keys[k], detail_key) == 0) {
                char buf[1024];
                snprintf(buf, sizeof(buf), "%s\n", detail->description);
                typewriter_u8(buf, output_speed_regular);
                return true;
            }
        }
    }
    return false;
}

void parse_and_execute_command(const char *cmd) {
    char cmd_copy[1024];
    strncpy(cmd_copy, cmd, sizeof(cmd_copy) - 1);
    cmd_copy[sizeof(cmd_copy) - 1] = '\0';
    to_uppercase(cmd_copy);

    #ifdef DEBUG 
    printf("DEBUG: Received command: '%s'\n", cmd_copy);
    #endif

    if (strcmp(cmd_copy, "HELP\n") == 0) {
        const char *help_text = 
            "Available commands:\n"
            "  HELP             - Show this help message\n"
            "  LOOK             - Look around the current room\n"
            "  EXIT             - Exit the program\n"
            "  (I)NVENTORY      - Show your inventory\n"
            "  TAKE <item>      - Take an item\n"
            "  DROP <item>      - Drop an item\n"
            "  E(X)AMINE <item> - Examine an item)\n";
        typewriter_u8(help_text, 40.0);
        return;
    } else if (strcmp(cmd_copy, "EXIT\n") == 0) {
        typewriter_u8("Exiting program. Goodbye!\n", output_speed_regular);
        exit(0);
    } else if (strcmp(cmd_copy, "LOOK\n") == 0) {
        #ifdef DEBUG
        printf("DEBUG: Executing LOOK command\n");
        #endif
        show_room_description();
        return;
    } else if (strcmp(cmd_copy, "TAKE ") == 0 || strncmp(cmd_copy, "TAKE ", 5) == 0) {
        char *item_name = strdup(cmd + 5); // original case
        to_uppercase(item_name);
        take_item(item_name);
        return;
    } else if (strcmp(cmd_copy, "INVENTORY\n") == 0 || strcmp(cmd_copy, "INV\n") == 0 || strcmp(cmd_copy, "I\n") == 0) {
        show_inventory();
        return;
    } else if (strcmp(cmd_copy, "DROP ") == 0 || strncmp(cmd_copy, "DROP ", 5) == 0) {
        char *item_name = strdup(cmd + 5); // original case
        to_uppercase(item_name);
        drop_item(item_name);
        return;
    } else if (strcmp(cmd_copy, "EXAMINE ") == 0 || strncmp(cmd_copy, "EXAMINE ", 8) == 0 ||
               strcmp(cmd_copy, "X ") == 0 || strncmp(cmd_copy, "X ", 2) == 0) {
        char *item_name = NULL;
        if (strncmp(cmd_copy, "EXAMINE ", 8) == 0) {
            item_name = strdup(cmd + 8); // original case
        } else {
            item_name = strdup(cmd + 2); // original case
        }
        if(item_name[strlen(item_name) - 1] == '\n') {
            item_name[strlen(item_name) - 1] = '\0'; // remove newline
        }
        to_uppercase(item_name);
        bool found_item = false;
        found_item = examine_item(item_name);
        if (!found_item) {
            found_item = examine_room_detail(item_name);
            if(!found_item) typewriter_u8("You don't see that here or in your inventory.\n", output_speed_regular);
        }
        return;
    }
    
    // normalize directions from shortcuts
    if(strcmp(cmd_copy, "N\n") == 0) strcpy(cmd_copy, "NORTH\n");
    else if(strcmp(cmd_copy, "S\n") == 0) strcpy(cmd_copy, "SOUTH\n");
    else if(strcmp(cmd_copy, "E\n") == 0) strcpy(cmd_copy, "EAST\n");
    else if(strcmp(cmd_copy, "W\n") == 0) strcpy(cmd_copy, "WEST\n");
    else if(strcmp(cmd_copy, "U\n") == 0) strcpy(cmd_copy, "UP\n");
    else if(strcmp(cmd_copy, "D\n") == 0) strcpy(cmd_copy, "DOWN\n");

    if(cmd_copy[strlen(cmd_copy) - 1] == '\n') {
        cmd_copy[strlen(cmd_copy) - 1] = '\0'; // remove newline
    }

    if (is_direction_in_current_room(cmd_copy)) {
        move_player_in_direction(cmd_copy);
        return;
    }

    if(current_room()->cmd_handler != NULL) {
        if(current_room()->cmd_handler(cmd_copy)) return;
    }
    
    typewriter_u8("Unknown command.\n", output_speed_regular);
}
#include "items.h"
#include "utils.h"
#include "rooms.h"
#include <string.h>
#include <stdio.h>

/*Item items [] = {
    {0, "Wrench", "A sturdy wrench.", ITEM_NOT_IN_GAME, {"tool"}},
    {1, "Keycard", "A keycard with access to restricted areas.", 1, {"card", "access card"}}
};*/

void load_items() {
    for(int i = 0; i < MAX_ITEMS_IN_GAME; ++i) {
        items[i] = (Item){.id = -1}; // mark all items as not in game
    }
    items[IID_WRENCH] = (Item){0, "Wrench", "A sturdy wrench.", ITEM_NOT_IN_GAME, {"tool"}};
    items[IID_KEYCARD] = (Item){1, "Keycard", "A keycard with access to restricted areas.", RID_HALLWAY, {"card", "access card"}};
}

bool item_has_name(Item *item, const char *name) {
    char item_name_upper[256];
    strncpy(item_name_upper, item->name, sizeof(item_name_upper) - 1);
    item_name_upper[sizeof(item_name_upper) - 1] = '\0';
    to_uppercase(item_name_upper);
    if (strcmp(item_name_upper, name) == 0) {
        return true;
    }
    // check aliases
    for (size_t i = 0; i < 10; ++i) {
        if (item->alias[i] == NULL) continue;
        char alias_upper[256];
        strncpy(alias_upper, item->alias[i], sizeof(alias_upper) - 1);
        alias_upper[sizeof(alias_upper) - 1] = '\0';
        to_uppercase(alias_upper);
        if (strcmp(alias_upper, name) == 0) {
            return true;
        }
    }
    return false;
}

void take_item(char *item_name) {
    if (item_name[strlen(item_name) - 1] == '\n') {
        item_name[strlen(item_name) - 1] = '\0'; // remove newline
    }
    #ifdef DEBUG
    printf("DEBUG: Attempting to take item '%s'\n", item_name);
    #endif
    Room *current_room = map[position];
    bool found_item = false;
    for (size_t i = 0; i < sizeof(items)/sizeof(items[0]); ++i) {
        #ifdef DEBUG
        printf("DEBUG: Checking item '%s' in room ID %d\n", items[i].name, items[i].location_room_id);
        #endif
        if (items[i].location_room_id == current_room->id && item_has_name(&items[i], item_name)) {
            items[i].location_room_id = ITEM_CARRIED;
            char buf[256];
            snprintf(buf, sizeof(buf), "You take the %s.\n", items[i].name);
            typewriter_u8(buf, output_speed_regular);
            found_item = true;
            break;
        }
    }
    if (!found_item) {
        typewriter_u8("There is no such item here.\n", output_speed_regular);
    }
}

void drop_item(const char *item_name) {
    char item_name_upper[256];
    strncpy(item_name_upper, item_name, sizeof(item_name_upper) - 1);
    item_name_upper[sizeof(item_name_upper) - 1] = '\0';
    if (item_name_upper[strlen(item_name_upper) - 1] == '\n') {
        item_name_upper[strlen(item_name_upper) - 1] = '\0'; // remove newline
    }
    to_uppercase(item_name_upper);
    #ifdef DEBUG
    printf("DEBUG: Attempting to drop item '%s'\n", item_name_upper);
    #endif
    bool found_item = false;
    for (size_t i = 0; i < sizeof(items)/sizeof(items[0]); ++i) {
        char item_in_inv_upper[256];
        strncpy(item_in_inv_upper, items[i].name, sizeof(item_in_inv_upper) - 1);
        item_in_inv_upper[sizeof(item_in_inv_upper) - 1] = '\0';
        to_uppercase(item_in_inv_upper);
        if (items[i].location_room_id == ITEM_CARRIED && item_has_name(&items[i], item_name_upper)) {
            items[i].location_room_id = map[position]->id;
            char buf[256];
            snprintf(buf, sizeof(buf), "You drop the %s.\n", items[i].name);
            typewriter_u8(buf, output_speed_regular);
            found_item = true;
            break;
        }
    }
    if (!found_item) {
        typewriter_u8("You are not carrying that item.\n", output_speed_regular);
    }
}
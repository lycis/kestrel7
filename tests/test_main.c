#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../utils.h"
#include "../items.h"
#include "../rooms.h"

static void reset_map(void) {
    for (size_t i = 0; i < MAX_ROOMS_IN_GAME; ++i) {
        map[i] = NULL;
    }
}

static void test_to_uppercase(void) {
    char buffer[] = "Hello, World! 123";
    to_uppercase(buffer);
    assert(strcmp(buffer, "HELLO, WORLD! 123") == 0);
}

static void test_item_has_name(void) {
    Item item = {
        .id = 1,
        .name = "Keycard",
        .description = "Test item",
        .location_room_id = RID_HALLWAY,
        .alias = {"card", "access card", NULL},
    };

    assert(item_has_name(&item, "KEYCARD"));
    assert(item_has_name(&item, "CARD"));
    assert(item_has_name(&item, "ACCESS CARD"));
    assert(!item_has_name(&item, "WRENCH"));
}

static void test_is_direction_in_current_room(void) {
    reset_map();
    position = RID_CREW_QUARTERS;

    Room *room = calloc(1, sizeof(Room));
    assert(room != NULL);

    room->id = RID_CREW_QUARTERS;
    room->name = "Test Room";
    room->description = "Test description";
    room->exits[0] = (Exit){.direction = "NORTH", .to_room_id = RID_HALLWAY};
    room->exits[1] = (Exit){.direction = "EAST", .to_room_id = RID_ENGINE_ROOM};
    map[position] = room;

    assert(is_direction_in_current_room("north"));
    assert(is_direction_in_current_room("EAST"));
    assert(!is_direction_in_current_room("SOUTH"));

    free(room);
    map[position] = NULL;
}

int main(void) {
    debug_enabled = false;

    test_to_uppercase();
    printf("[PASS] to_uppercase\n");

    test_item_has_name();
    printf("[PASS] item_has_name\n");

    test_is_direction_in_current_room();
    printf("[PASS] is_direction_in_current_room\n");

    printf("All tests passed!\n");
    return 0;
}

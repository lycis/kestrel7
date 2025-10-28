#include <locale.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <wchar.h>   // mbrtowc, mbstate_t
#include <stdbool.h>
#include <unistd.h>  // usleep

#define VERSION "0.1"
#define MAX_EXIT_SIZE 6

#define ITEM_CARRIED -1
#define ITEM_NOT_IN_GAME -2

/**** Prototypes ****/
void parse_and_execute_command(const char *cmd);
void typewriter_u8(const char *u8, double cps);

/**** Resources  ****/
static const char T_INTRO[] = {
#embed "texts/0_intro.txt"  
, 0
};

/*** Room Definitions ****/
typedef struct Exit {
    const char *direction;
    int to_room_id;
} Exit;

typedef struct Room {
    int id;
    const char *name;
    const char *description;
    struct Exit exits[MAX_EXIT_SIZE]; // North, East, South, West, Up, Down
    bool (*cmd_handler)(const char *cmd);

} Room;

typedef struct Item {
    int id;
    const char *name;
    const char *description;
    int location_room_id; // -1 if carried by player, -2 if not in game
    const char *alias[10];
} Item;

Item items [] = {
    {0, "Wrench", "A sturdy wrench.", ITEM_NOT_IN_GAME, {"tool"}},
    {1, "Keycard", "A keycard with access to restricted areas.", 1, {"card", "access card"}}
};


/**** Room Handlers ****/
bool rh_crew_quarters(const char *cmd) {
    #ifdef DEBUG
    printf("DEBUG: In Crew Quarters room handler with command: %s\n", cmd);
    #endif

    if(strncmp(cmd, "SLEEP", 5) == 0) {
        typewriter_u8("You lie down on your bunk and close your eyes for a moment. You feel rested.\n", 30.0);
        return true;
    } else if(strncmp(cmd, "SEARCH BUNK", 9) == 0 || strncmp(cmd, "SEARCH BUNKS", 13) == 0) {
        typewriter_u8("You search your bunk and find a wrench tucked under the pillow.\n", 30.0);
        items[0].location_room_id = ITEM_CARRIED;
        return true;
    } else if(strncmp(cmd, "SEARCH", 6) == 0) {
        if(cmd[6] == 0) typewriter_u8("Where do you want to search?\n", 30.0);
        else typewriter_u8("You cannot search there.\n", 30.0);
        return true;
    }
    return false;
}

/**** Game Globals ****/
Room map [] = {
    {0, "Crew Quarters", "You are in the crew quarters.", {{"EAST", 1}}, rh_crew_quarters},
    {1, "Hallway", "You are in a long hallway.", {{"WEST", 0}, {"SOUTH", 2}}},
    {2, "Engine Room", "You are in the engine room.", {{"NORTH", 1}}}
};

unsigned int position = 0; // Starting in Crew Quarters

double output_speed_regular = 30.0; // by default we print at 30 characters per second

/**** Helper Functions ****/
static void sleep_ms(int ms) { usleep(ms * 1000); }

static size_t next_codepoint_len(const char *s, size_t len, size_t pos, wchar_t *out) {
    mbstate_t st = (mbstate_t){0};
    size_t k = mbrtowc(out, s + pos, len - pos, &st);
    if (k == (size_t)-1 || k == (size_t)-2) return 0; // invalid/incomplete
    if (k == 0) { *out = L'\0'; return 1; }           // NUL consumes 1
    return k;                                         // bytes consumed
}

static bool is_ascii_punct_byte(char b) {
    return strchr(".,;:!?…", (unsigned char)b) != NULL;
}

static bool is_space_byte(char b) {
    return b == ' ' || b == '\t';
}

void typewriter_u8(const char *u8, double cps) {
    if (cps <= 0) cps = output_speed_regular;                // code points per second
    int base_ms = (int)(1000.0 / cps);

    setvbuf(stdout, NULL, _IONBF, 0);        // snappy output

    size_t len = strlen(u8);
    for (size_t pos = 0; pos < len; ) {
        wchar_t wc;
        size_t clen = next_codepoint_len(u8, len, pos, &wc);
        if (!clen) break;                    // stop on decode error

        fwrite(u8 + pos, 1, clen, stdout);   // echo exact bytes

        if (u8[pos] == '\n')                               sleep_ms(base_ms * 2);
        else if (is_space_byte(u8[pos]))                   sleep_ms(base_ms / 2);
        else if (clen == 1 && is_ascii_punct_byte(u8[pos])) sleep_ms(base_ms * 3);
        else                                               sleep_ms(base_ms);

        pos += clen;
    }
}

void to_uppercase(char *str) {
    for ( ; *str; ++str) {
        if (*str >= 'a' && *str <= 'z') {
            *str = *str - ('a' - 'A');
        }
    }
}

Room* current_room() {
    return &map[position];
}

bool is_direction_in_current_room(const char *dir) {
    #ifdef DEBUG
    printf("DEBUG: Checking if direction '%s' is valid in room ID %d\n", dir, map[position].id);
    #endif

    Room *current_room = &map[position];
    Exit *exits = current_room->exits;
    
    for(int i=0; i < MAX_EXIT_SIZE; ++i) {
        if (exits[i].direction == NULL) continue;
        char *cpy_dir = strdup(dir);
        to_uppercase(cpy_dir);
        char *cpy_exit_dir = strdup(exits[i].direction);
        to_uppercase(cpy_exit_dir);
        #ifdef DEBUG
        printf("DEBUG: Comparing '%s' with exit direction '%s'\n", cpy_dir, cpy_exit_dir);
        #endif
        if (strcmp(cpy_dir, cpy_exit_dir) == 0) return true;
    }

    #ifdef DEBUG
    printf("DEBUG: Direction '%s' is NOT valid in room ID %d\n", dir, map[position].id);
    #endif
    return false;
}

void move_player_in_direction(const char *dir) {
    Room *current_room = &map[position];
    Exit *exits = current_room->exits;
    for(int i=0; i < MAX_EXIT_SIZE; ++i) {
        if (exits[i].direction == NULL) continue;
        char *cpy_dir = strdup(dir);
        to_uppercase(cpy_dir);
        char *cpy_exit_dir = strdup(exits[i].direction);
        to_uppercase(cpy_exit_dir);
        if (strcmp(cpy_dir, cpy_exit_dir) == 0) {
            position = exits[i].to_room_id;
            Room *new_room = &map[position];
            char buf[1024];
            snprintf(buf, sizeof(buf), "You move %s to the %s.\n", exits[i].direction, new_room->name);
            typewriter_u8(buf, output_speed_regular);
            parse_and_execute_command("LOOK\n");
            return;
        }
    }
}

void show_room_description() {
    Room *current_room = &map[position];
    char buf[2048];
    snprintf(buf, sizeof(buf), "%s\n\n%s\n", current_room->name, current_room->description);
    typewriter_u8(buf, output_speed_regular);

    // show items in the room
    char items_buf[256] = "You see: ";
    bool first_item = true;
    #ifdef DEBUG
    printf("DEBUG: Listing items in room ID %d\n", current_room->id);
    #endif
    for (size_t i = 0; i < sizeof(items)/sizeof(items[0]); ++i) {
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
        typewriter_u8(items_buf, output_speed_regular);
    }

    // show exits
    Exit *exits = current_room->exits;
    char exits_buf[256] = "Exits: ";
    bool first = true;
    #ifdef DEBUG
    printf("DEBUG: Listing exits for room ID %d\n", current_room->id);
    #endif
    for(int i=0; i < MAX_EXIT_SIZE; ++i) {
        if (exits[i].direction == NULL) continue;
        if (!first) {
            strncat(exits_buf, ", ", sizeof(exits_buf) - strlen(exits_buf) - 1);
        }
        strncat(exits_buf, exits[i].direction, sizeof(exits_buf) - strlen(exits_buf) - 1);
        first = false; 
    }
    strncat(exits_buf, "\n", sizeof(exits_buf) - strlen(exits_buf) - 1);
    typewriter_u8(exits_buf, output_speed_regular);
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
    Room *current_room = &map[position];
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
            items[i].location_room_id = map[position].id;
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

void parse_and_execute_command(const char *cmd) {
    char cmd_copy[1024];
    strncpy(cmd_copy, cmd, sizeof(cmd_copy) - 1);
    cmd_copy[sizeof(cmd_copy) - 1] = '\0';
    to_uppercase(cmd_copy);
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
        for (size_t i = 0; i < sizeof(items)/sizeof(items[0]); ++i) {
            char item_in_inv_upper[256];
            strncpy(item_in_inv_upper, items[i].name, sizeof(item_in_inv_upper) - 1);
            item_in_inv_upper[sizeof(item_in_inv_upper) - 1] = '\0';
            to_uppercase(item_in_inv_upper);
            #ifdef DEBUG
            printf("DEBUG: Examining item '%s' (looking for '%s')\n", item_in_inv_upper, item_name);
            #endif
            if (strcmp(item_in_inv_upper, item_name) == 0) {
                char buf[1024];
                snprintf(buf, sizeof(buf), "%s\n", items[i].description);
                typewriter_u8(buf, output_speed_regular);
                found_item = true;
                break;
            }
        }
        if (!found_item) {
            typewriter_u8("You don't see that item here or in your inventory.\n", output_speed_regular);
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

void parse_args(int argc, char *argv[]) {
    for (int i = 1; i < argc; ++i) {
        // set output speed
        if (strcmp(argv[i], "--speed") == 0 && i + 1 < argc) {
            output_speed_regular = atof(argv[i + 1]);
            printf("Output Speed set to %f\n", output_speed_regular);
            i++; // skip next arg
        } else if(strcmp(argv[i], "--help") == 0) {
            printf("Kestral-7 Help:\n");
            printf("  --speed <cps>   Set output speed in characters per second\n");
            printf("  --help          Show this help message\n");
            exit(0);
        }
    }
}

int main(int argc, char *argv[]) {
    char buf[256];
    setlocale(LC_ALL, ""); // honor your UTF-8 environment

    parse_args(argc, argv);

    sprintf(buf, "Kestral-7 %s\n\n", VERSION);
    #ifdef DEBUG
    strcat(buf, "DEBUG MODE ENABLED\n\n");
    #endif
    typewriter_u8(buf, output_speed_regular);
    typewriter_u8(T_INTRO, output_speed_regular);

    do {
        printf("\n> ");
        char line[1024];
        if (!fgets(line, sizeof(line), stdin)) break;
        parse_and_execute_command(line);
    } while(1);
    return 0;
}

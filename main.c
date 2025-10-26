#include <locale.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <wchar.h>   // mbrtowc, mbstate_t
#include <stdbool.h>
#include <unistd.h>  // usleep

#define VERSION "0.1"

/*** Room Definitions ****/
typedef struct Exit {
    const char *direction;
    int to_room_id;
} Exit;
typedef struct Room {
    int id;
    const char *name;
    const char *description;
    struct Exit exits[6]; // North, East, South, West, Up, Down
} Room;

/**** Game Globals ****/
Room map [] = {
    {0, "Crew Quarters", "You are in the crew quarters.", {{"EAST", 1}}},
    {1, "Hallway", "You are in a long hallway.", {{"WEST", 0}, {"SOUTH", 2}}},
    {2, "Engine Room", "You are in the engine room.", {{"NORTH", 1}}}
};

unsigned int position = 0; // Starting in Crew Quarters

double output_speed_regular = 30.0; // by default we print at 30 characters per second

/**** Resources  ****/
static const char T_INTRO[] = {
#embed "texts/0_intro.txt"  
, 0
};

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

void parse_and_execute_command(const char *cmd) {
    char cmd_copy[1024];
    strncpy(cmd_copy, cmd, sizeof(cmd_copy) - 1);
    cmd_copy[sizeof(cmd_copy) - 1] = '\0';
    to_uppercase(cmd_copy);
    if (strcmp(cmd_copy, "HELP\n") == 0) {
        const char *help_text = 
            "Available commands:\n"
            "  HELP - Show this help message\n"
            "  LOOK - Look around the current room\n"
            "  EXIT - Exit the program\n";
        typewriter_u8(help_text, 40.0);
    } else if (strcmp(cmd_copy, "EXIT\n") == 0) {
        typewriter_u8("Exiting program. Goodbye!\n", output_speed_regular);
        exit(0);
    } else if (strcmp(cmd_copy, "LOOK\n") == 0) {
        Room *current_room = &map[position];
        char buf[1024];
        snprintf(buf, sizeof(buf), "%s\n%s\n", current_room->name, current_room->description);
        typewriter_u8(buf, output_speed_regular);
    } else {
        typewriter_u8("Unknown command. Type HELP for a list of commands.\n", 40.0);
    }
}

int main(void) {
    char buf[256];
    setlocale(LC_ALL, ""); // honor your UTF-8 environment
    sprintf(buf, "Kestral-7 %s\n\n", VERSION);
    typewriter_u8(buf, 28.0);
    typewriter_u8(T_INTRO, 20.0);

    do {
        printf("\n> ");
        char line[1024];
        if (!fgets(line, sizeof(line), stdin)) break;
        parse_and_execute_command(line);
    } while(1);
    return 0;
}

#include <locale.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "game.h"
#include "items.h"
#include "rooms.h"
#include "utils.h"
#include "parse_cmd.h"

#define VERSION "0.1"

static const char T_INTRO[] = {
#embed "texts/0_intro.txt"  
, 0
};

/**** Helper Functions ****/


void parse_args(int argc, char *argv[]) {
    for (int i = 1; i < argc; ++i) {
        // set output speed
        if (strcmp(argv[i], "--speed") == 0 && i + 1 < argc) {
            output_speed_regular = atof(argv[i + 1]);
            printf("Output Speed set to %f\n", output_speed_regular);
            i++; // skip next arg
        } else if (strcmp(argv[i], "--debug") == 0) {
            debug_enabled = true;
            debug_print("DEBUG: Debug mode enabled via command line\n");
        } else if(strcmp(argv[i], "--help") == 0) {
            printf("Kestral-7 Help:\n");
            printf("  --speed <cps>   Set output speed in characters per second\n");
            printf("  --debug         Enable debug logging\n");
            printf("  --help          Show this help message\n");
            exit(0);
        }
    }

    if(output_speed_regular <= 0) {
        output_speed_regular = 40.0; // default speed
    }
}

int main(int argc, char *argv[]) {
    char buf[256];
    setlocale(LC_ALL, ""); // honor your UTF-8 environment

    parse_args(argc, argv);

    load_items();
    load_rooms();

    sprintf(buf, "Kestral-7 %s\n\n", VERSION);
    if (debug_enabled) {
        strcat(buf, "DEBUG MODE ENABLED\n\n");
    }
    typewriter(buf);
    typewriter(T_INTRO);

    do {
        printf("\n> ");
        char line[1024];
        if (!fgets(line, sizeof(line), stdin)) break;
        parse_and_execute_command(line);
    } while(1);
    return 0;
}

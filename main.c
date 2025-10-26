#include <locale.h>
#include "typewriter.h"
#include <stdio.h>
#include <string.h>
#include "res.h"
#include <stdlib.h>

#define VERSION "0.1"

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
            "  EXIT - Exit the program\n";
        typewriter_u8(help_text, 40.0);
    } else if (strcmp(cmd_copy, "EXIT\n") == 0) {
        typewriter_u8("Exiting program. Goodbye!\n", 30.0);
        exit(0);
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

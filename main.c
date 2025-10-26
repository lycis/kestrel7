#include <locale.h>
#include "typewriter.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    setlocale(LC_ALL, ""); // honor your UTF-8 environment
    typewriter_u8("Kestral-7 v0.1\n\n", 28.0);

    do {
        printf("> ");
        char line[1024];
        if (!fgets(line, sizeof(line), stdin)) break;
        if(strncmp(line,"exit\n",5) == 0 || strncmp(line,"quit\n",5) == 0) break;
    } while(1);
    return 0;
}

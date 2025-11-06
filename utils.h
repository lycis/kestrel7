#ifndef _UTILS_H
#define _UTILS_H
#include "game.h"

extern Item items[];
extern Room *map[];
//extern unsigned int position;
extern double output_speed_regular;
extern bool debug_enabled;

void to_uppercase(char *str);
void typewriter(const char *u8);
Room* current_room();
void debug_print(const char *fmt, ...);

#endif

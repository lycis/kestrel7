#ifndef _UTILS_H
#define _UTILS_H
#include "game.h"

extern Item items[];
extern Room *map[];
extern unsigned int position;
extern double output_speed_regular;

void to_uppercase(char *str);
void typewriter_u8(const char *u8, double cps);
Room* current_room();

#endif
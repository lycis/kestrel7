#ifndef _ROOMS_H_
#define _ROOMS_H_
#include "game.h"

#define MAX_ROOMS_IN_GAME 1024

enum RoomIDs {
    RID_CREW_QUARTERS,
    RID_HALLWAY,
    RID_ENGINE_ROOM,
};

extern Room *map[MAX_ROOMS_IN_GAME];
extern unsigned int position;

void load_rooms();
bool is_direction_in_current_room(const char *dir);
void show_room_description();
void move_player_in_direction(const char *dir);
void add_detail(Room *room, Detail detail);

#endif

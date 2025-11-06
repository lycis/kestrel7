#ifndef _ITEMS_H_
#define _ITEMS_H_
#include "game.h"

#define MAX_ITEMS_IN_GAME 1024

extern Item items[MAX_ITEMS_IN_GAME];

bool item_has_name(Item *item, const char *name);
void take_item(char *item_name);
void load_items();
void drop_item(const char *item_name);

enum ItemIDs {
    IID_WRENCH,
    IID_KEYCARD,
};


#endif

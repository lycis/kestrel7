CC      := cc
CFLAGS  := -std=c23 -Wall -O2
OBJS    := main.o rooms/crew_quarters.o rooms/hallway.o rooms/engine_room.o utils.o items.o rooms.o parse_cmd.o
NAME    := kestrel7

all: clean main

debug: CFLAGS += -DDEBUG -g
debug: main

main: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $(NAME)

clean:
	rm -f $(OBJS) $(NAME)

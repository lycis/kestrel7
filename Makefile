CC      := gcc
CFLAGS  := -std=gnu23 -Wall -O2
OBJS    := main.o rooms/crew_quarters.o rooms/hallway.o rooms/engine_room.o utils.o items.o rooms.o parse_cmd.o
NAME    := kestrel7
TEST_BIN := tests/kestrel7_tests
TEST_OBJS := tests/test_main.o rooms/crew_quarters.o rooms/hallway.o rooms/engine_room.o utils.o items.o rooms.o parse_cmd.o

all: clean main

debug: CFLAGS += -DDEBUG -g
debug: main

main: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $(NAME)

tests: $(TEST_BIN)

$(TEST_BIN): $(TEST_OBJS)
	$(CC) $(CFLAGS) $^ -o $@

tests/test_main.o: tests/test_main.c
	$(CC) $(CFLAGS) -I. -c $< -o $@

clean:
	rm -f $(OBJS) $(NAME) $(TEST_BIN) tests/test_main.o

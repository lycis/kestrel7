CC      := cc
CFLAGS  := -std=c23 -Wall -O2
OBJS    := main.o
NAME    := kestrel7

all: clean main

debug: CFLAGS += -DDEBUG -g
debug: main

main: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $(NAME)

clean:
	rm -f $(OBJS) $(NAME)

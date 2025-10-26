CC      := cc
CFLAGS  := -std=c23 -Wall -Wextra -O2
OBJS    := typewriter.o main.o
NAME    := kestral7

main: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $(NAME)

%.o: %.c typewriter.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(NAME)

CC      := cc
CFLAGS  := -std=c23 -Wall -O2
OBJS    := main.o
NAME    := kestrel7

main: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $(NAME)

clean:
	rm -f $(OBJS) $(NAME)

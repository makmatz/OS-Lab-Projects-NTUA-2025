all: er4

CC = gcc
CFLAGS = -Wall -O2

er4: main.o dispatcher.o frontend.o worker.o common.o
		$(CC) $(CFLAGS) $^ -o $@

main.o: src/main.c
		$(CC) $(CFLAGS) -c $^

%.o: src/%.c src/%.h
		$(CC) $(CFLAGS) -c $<

clean:
		rm -f *.o er4
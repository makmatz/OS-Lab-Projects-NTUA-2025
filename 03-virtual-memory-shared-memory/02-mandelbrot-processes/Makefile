CC = gcc
CFLAGS = -Wall -O2 -pthread

all: mandel-fork-sem mandel-fork-nosem

mandel-fork-sem: mandel-fork-sem.o mandel-lib.o mandel-help.o
	$(CC) $(CFLAGS) -o $@ $^

mandel-fork-nosem: mandel-fork-nosem.o mandel-lib.o mandel-help.o
	$(CC) $(CFLAGS) -o $@ $^

mandel-lib.o: mandel-lib.h mandel-lib.c
	$(CC) $(CFLAGS) -c -o mandel-lib.o mandel-lib.c

mandel-help.o: mandel-help.h mandel-help.c
	$(CC) $(CFLAGS) -c -o mandel-help.o mandel-help.c

mandel-fork-sem.o: mandel.c
	$(CC) $(CFLAGS) -DMANDEL_SEM -c -o mandel-fork-sem.o mandel.c

mandel-fork-nosem.o: mandel.c
	$(CC) $(CFLAGS) -DMANDEL_NOSEM -c -o mandel-fork-nosem.o mandel.c

clean:
	rm -f *.o mandel-fork-sem mandel-fork-nosem
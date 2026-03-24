CC = gcc
CFLAGS = -Wall -O2 -pthread

all: mandel-sem mandel-cond

mandel-sem: mandel-sem.o mandel-lib.o mandel-help.o
	$(CC) $(CFLAGS) -o $@ $^

mandel-cond: mandel-cond.o mandel-lib.o mandel-help.o
	$(CC) $(CFLAGS) -o $@ $^

mandel-lib.o: mandel-lib.h mandel-lib.c
	$(CC) $(CFLAGS) -c -o mandel-lib.o mandel-lib.c

mandel-help.o: mandel-help.h mandel-help.c
	$(CC) $(CFLAGS) -c -o mandel-help.o mandel-help.c

mandel-sem.o: mandel.c
	$(CC) $(CFLAGS) -DMANDEL_SEM -c -o mandel-sem.o mandel.c

mandel-cond.o: mandel.c
	$(CC) $(CFLAGS) -DMANDEL_COND -c -o mandel-cond.o mandel.c

clean:
	rm -f *.o mandel-sem mandel-cond
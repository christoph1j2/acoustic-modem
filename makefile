CC=gcc
EXE=modem.exe
OBJS=modem.o
CFLAGS=-Wall -Wextra -std=c99 -pedantic

$(EXE): $(OBJS)
	$(CC) $(OBJS) -o $(EXE) $(CFLAGS)

.c.o:
	$(CC) $^ -c $(CFLAGS)
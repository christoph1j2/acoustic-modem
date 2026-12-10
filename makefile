CC=gcc
EXE=modem.exe
OBJS=modem.o encoder.o crc-32.o hamming-interleave.o matrix.o dsp.o wav-io.o decoder.o
CFLAGS=-Wall -Wextra -std=c89 -pedantic -lm

.INTERMEDIATE: $(OBJS)

$(EXE): $(OBJS)
	$(CC) $(OBJS) -o $(EXE) $(CFLAGS)

.c.o:
	$(CC) $^ -c $(CFLAGS)
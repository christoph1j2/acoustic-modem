CC=gcc
EXE=modem.exe
CFLAGS=-g -O0 -Wall -Wextra -std=c89 -pedantic -lm

SRC_DIR = src
INC_DIR = headers
BLD_DIR = build
DAT_DIR = data

SRCS = $(addprefix $(SRC_DIR)/, \
	modem.c \
	encoder.c \
	crc-32.c \
	hamming-interleave.c \
	matrix.c \
	dsp.c \
	wav-io.c \
	decoder.c)

OBJS := $(SRCS:$(SRC_DIR)/%.c=$(BLD_DIR)/%.o)

$(EXE): $(OBJS)
	$(CC) $(OBJS) -o $(EXE) $(CFLAGS)

$(BLD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) -I$(INC_DIR) -c $< -o $@ $(CFLAGS)

clean:
	$(RM) -r $(BLD_DIR) $(EXE)

.PHONY: run

BIN = program

CFLAGS = -lSDL2 -lm -O3 -Wall -Werror

$(BIN): main.c
	gcc main.c -I/usr/include/SDL2/ $(CFLAGS) -o $(BIN)

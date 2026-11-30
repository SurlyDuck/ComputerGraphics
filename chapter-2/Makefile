.PHONY: clear all run

CFLAGS= -ggdb -I -std=c99 -Wall -Wextra -pedantic
LFLAGS= -L../libs/ -l:core.a -lX11 -lm -lGL

all: primitives run

primitives: primitives.c
	$(CC) $(CFLAGS) -o primitives primitives.c $(LFLAGS)

run: 
	./primitives

clear:
	rm ./primitives

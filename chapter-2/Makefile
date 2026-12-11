.PHONY: clear all run

CFLAGS= -ggdb -I -std=c99 -Wall -Wextra -pedantic
LFLAGS= -L../libs/ -l:core.a -lX11 -lm -lGL

all: primitives 3d

primitives: primitives.c
	$(CC) $(CFLAGS) -o primitives primitives.c $(LFLAGS)

3d: 3d.c
	$(CC) $(CFLAGS) -o 3d 3d.c $(LFLAGS)

run: 
	./primitives

clear:
	rm ./primitives

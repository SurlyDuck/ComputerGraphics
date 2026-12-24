.PHONY: run clean

CFLAGS=-ggdb -I../include/ -std=c99 -Wall -Wextra -pedantic
LDFLAGS=-L../libs -l:core.a -lGL -lX11 -lm

all: run

run: polygons
	./polygons

polygons: polygons.c
	$(CC) $(CFLAGS) -o polygons polygons.c $(LDFLAGS)

clean:
	rm polygons


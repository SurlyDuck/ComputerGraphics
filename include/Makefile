.PHONY: all clean

CFLAGS=-ggdb -std=c99 -Wall -Wextra -pedantic
OUTPUT=../libs/
OBJS=core.o display.o

all: clean $(OUTPUT)core.a

$(OUTPUT)core.a: $(OBJS)
	ar rcs core.a $(OBJS)
	@printf 'CREATE $(OUTPUT)core.a\nADDLIB core.a\nADDLIB $(OUTPUT)libraylib.a\nSAVE\nEND\n' | ar -M
	ranlib $(OUTPUT)core.a

clean:
	rm -f $(OUTPUT)core.a
	

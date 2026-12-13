CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -I.

all: programa

programa: build build/programa

build/programa: build/main.o build/Arvore_avl.o build/menu.o
	$(CC) $(CFLAGS) -o build/programa build/main.o build/Arvore_avl.o build/menu.o -lm

build:
	mkdir -p build

build/main.o: main.c Arvore_avl.h menu.h
	$(CC) $(CFLAGS) -c main.c -o build/main.o

build/Arvore_avl.o: Arvore_avl.c Arvore_avl.h
	$(CC) $(CFLAGS) -c Arvore_avl.c -o build/Arvore_avl.o

build/menu.o: menu.c menu.h Arvore_avl.h
	$(CC) $(CFLAGS) -c menu.c -o build/menu.o

clean:
	rm -rf build
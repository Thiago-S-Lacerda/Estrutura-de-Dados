CC     = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -Iinclude

HEADERS = include/Arvore_avl.h include/menu.h

all: programa

programa: build build/programa

build/programa: build/main.o build/Arvore_avl.o build/menu.o
	$(CC) $(CFLAGS) -o build/programa build/main.o build/Arvore_avl.o build/menu.o -lm

build:
	mkdir -p build

build/main.o: src/main.c $(HEADERS)
	$(CC) $(CFLAGS) -c src/main.c -o build/main.o

build/Arvore_avl.o: src/Arvore_avl.c $(HEADERS)
	$(CC) $(CFLAGS) -c src/Arvore_avl.c -o build/Arvore_avl.o

build/menu.o: src/menu.c $(HEADERS)
	$(CC) $(CFLAGS) -c src/menu.c -o build/menu.o

clean:
	rm -rf build

.PHONY: all programa clean

CC = gcc
CFLAGS = -Wall -Iinclude

default: all

all: build/main

build/main: build/img-reader.o build/nn-init.o build/main.o
	$(CC) build/nn-init.o build/img-reader.o build/main.o -o build/main

build/main.o: src/main.c
	$(CC) $(CFLAGS) -c src/main.c -o build/main.o
build/nn-init.o: src/init/nn-init.c
	mkdir -p build
	$(CC) $(CFLAGS) -c src/init/nn-init.c -o build/nn-init.o

build/img-reader.o: src/init/img-reader.c
	mkdir -p build
	$(CC) $(CFLAGS) -c src/init/img-reader.c -o build/img-reader.o


clean:
	rm -rf build

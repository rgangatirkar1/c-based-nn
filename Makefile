
CC = gcc
CFLAGS = -Wall -Iinclude

default: all

all: build/main

build/main: build/img-reader.o build/nn-init.o build/main.o include/neural-network.h
	$(CC) build/nn-init.o build/img-reader.o build/main.o -o build/main

build/main.o: src/main.c include/neural-network.h
	$(CC) $(CFLAGS) -c src/main.c -o build/main.o
build/nn-init.o: src/pretraining/nn-init.c include/neural-network.h
	mkdir -p build
	$(CC) $(CFLAGS) -c src/pretraining/nn-init.c -o build/nn-init.o

build/img-reader.o: src/pretraining/img-reader.c include/neural-network.h
	mkdir -p build
	$(CC) $(CFLAGS) -c src/pretraining/img-reader.c -o build/img-reader.o


clean:
	rm -rf build

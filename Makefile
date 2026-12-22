CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -Iinclude -Itests -g
SRC     = $(filter-out src/main.c, $(wildcard src/*.c))
OBJ     = $(SRC:src/%.c=build/%.o)
TESTS   = $(patsubst tests/%.c,build/%,$(wildcard tests/test_*.c))

all: build/spectre-sim

build/spectre-sim: $(OBJ) build/main.o
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build/test_%: tests/test_%.c $(OBJ) | build
	$(CC) $(CFLAGS) -o $@ $< $(OBJ)

build:
	mkdir -p build

test: $(TESTS)
	@for t in $(TESTS); do ./$$t; done

clean:
	rm -rf build

.PHONY: all test clean

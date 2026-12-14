CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -Isrc

.PHONY: all run test clean

all: lab-arrays

lab-arrays: src/main.c src/arrays.c src/arrays.h
	$(CC) $(CFLAGS) src/main.c src/arrays.c -o $@

test_arrays: tests/test_arrays.c src/arrays.c src/arrays.h
	$(CC) $(CFLAGS) tests/test_arrays.c src/arrays.c -o $@

run: lab-arrays
	./lab-arrays

test:
	bash tests/run_tests.sh

clean:
	rm -f lab-arrays test_arrays

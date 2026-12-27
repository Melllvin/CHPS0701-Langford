CC = gcc
CFLAGS = -std=gnu11 -O2 -Wall -Wextra

all: langford

langford: src/langford.c
	$(CC) $(CFLAGS) -o $@ $<

test: langford
	./tests/test_langford.sh

bench: langford
	./scripts/bench.sh

clean:
	rm -f langford

.PHONY: all test bench clean

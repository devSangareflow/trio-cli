CC = gcc
CFLAGS = -Wall -Wextra
SRC = src/trio.c
BIN = bin/trio
BATS = bats/bats-core/bin/bats

.PHONY: build test test-ci clean

build: $(BIN)

$(BIN): $(SRC)
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $(BIN)

test: build
	$(BATS) --pretty bats/

test-ci: build
	$(BATS) bats/

clean:
	rm -rf bin

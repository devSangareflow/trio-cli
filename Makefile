CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
DEPFLAGS = -MMD -MP
SRC_DIR = src
BUILD_DIR = build
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRC))
DEP = $(OBJ:.o=.d)
BIN = bin/trio
BATS = bats/bats-core/bin/bats

.PHONY: build test test-ci clean

build: $(BIN)

$(BIN): $(OBJ)
	mkdir -p bin
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

-include $(DEP)

test: build
	$(BATS) --pretty bats/

test-ci: build
	$(BATS) bats/

clean:
	rm -rf bin $(BUILD_DIR)

#include "board.h"

#include <stdbool.h>
#include <stdio.h>

// Initialization
// --------------

void board_init(struct Board *board) {
  for (int pos = 1; pos <= BOARD_SIZE; pos++)
    board_set_state(board, pos, BOARD_HIDDEN);
}

void board_set_card(struct Board *board, int pos, int value) {
  board->cards[pos - 1] = value;
}

void board_set_state(struct Board *board, int pos, char state) {
  board->state[pos - 1] = state;
}

// Queries
// -------

int board_card(const struct Board *board, int pos) {
  return board->cards[pos - 1];
}

bool board_is_taken(const struct Board *board, int pos) {
  return board->state[pos - 1] == BOARD_TAKEN;
}

bool board_find_invalid_state(const struct Board *board, char *state) {
  for (int c = 0; c < BOARD_SIZE; c++) {
    char s = board->state[c];
    if (s != BOARD_HIDDEN && s != BOARD_KNOWN && s != BOARD_TAKEN) {
      *state = s;
      return true;
    }
  }
  return false;
}

bool board_find_invalid_card(const struct Board *board, int *value) {
  for (int c = 0; c < BOARD_SIZE; c++) {
    int v = board->cards[c];
    if (board->state[c] != BOARD_TAKEN && (v < 1 || v > 12)) {
      *value = v;
      return true;
    }
  }
  return false;
}

// Actions
// -------

void board_flip(struct Board *board, int pos) {
  if (board->state[pos - 1] == BOARD_HIDDEN)
    board->state[pos - 1] = BOARD_KNOWN;
}

void board_take(struct Board *board, int pos) {
  board->state[pos - 1] = BOARD_TAKEN;
}

// Printing
// --------

void board_print(const struct Board *board) {
  for (int c = 0; c < BOARD_SIZE; c++) {
    if (c > 0) printf(" ");
    if (board->state[c] == BOARD_KNOWN)
      printf("%d", board->cards[c]);
    else
      printf("%c", board->state[c]);
  }
  printf("\n");
}

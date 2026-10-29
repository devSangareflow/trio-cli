// Board
//
// The board of a game: the cards placed face down at the beginning of the
// game and the state of each position (hidden, known or taken).
//
// Positions are numbered from 1 to `BOARD_SIZE`, as in the `flip`
// subcommand.

#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>

// Constants
// ---------

// The number of positions on the board
#define BOARD_SIZE 9
// The state of a position whose card was never flipped
#define BOARD_HIDDEN '?'
// The state of a position whose card was flipped at least once
#define BOARD_KNOWN 'K'
// The state of a position whose card was collected in a trio
#define BOARD_TAKEN '_'

// Types
// -----

// The state of the board
struct Board {
  // The card values on the board
  int cards[BOARD_SIZE];
  // The state of each position (`BOARD_HIDDEN`, `BOARD_KNOWN` or
  // `BOARD_TAKEN`)
  char state[BOARD_SIZE];
};

// Initialization
// --------------

/**
 * Initializes a board whose positions are all hidden
 *
 * @param board  The board to initialize
 */
void board_init(struct Board *board);

/**
 * Sets the card value at a position of the board
 *
 * @param board  The board to update
 * @param pos    The 1-based position
 * @param value  The card value
 */
void board_set_card(struct Board *board, int pos, int value);

/**
 * Sets the state of a position of the board
 *
 * @param board  The board to update
 * @param pos    The 1-based position
 * @param state  The state of the position
 */
void board_set_state(struct Board *board, int pos, char state);

// Queries
// -------

/**
 * Returns the card value at a position of the board
 *
 * @param board  The board
 * @param pos    The 1-based position
 * @return       The card value
 */
int board_card(const struct Board *board, int pos);

/**
 * Returns true if the card at a position was collected in a trio
 *
 * @param board  The board
 * @param pos    The 1-based position
 * @return       true if the position is taken, false otherwise
 */
bool board_is_taken(const struct Board *board, int pos);

/**
 * Searches the board for a state other than `BOARD_HIDDEN`, `BOARD_KNOWN` or
 * `BOARD_TAKEN`
 *
 * @param board  The board
 * @param state  Set to the first invalid state, if any
 * @return       true if an invalid state was found, false otherwise
 */
bool board_find_invalid_state(const struct Board *board, char *state);

/**
 * Searches the positions that are not taken for a card value outside the
 * range 1-12
 *
 * @param board  The board
 * @param value  Set to the first invalid value, if any
 * @return       true if an invalid value was found, false otherwise
 */
bool board_find_invalid_card(const struct Board *board, int *value);

// Actions
// -------

/**
 * Flips the card at a position of the board, which becomes known if it was
 * hidden
 *
 * @param board  The board to update
 * @param pos    The 1-based position
 */
void board_flip(struct Board *board, int pos);

/**
 * Marks the card at a position of the board as collected in a trio
 *
 * @param board  The board to update
 * @param pos    The 1-based position
 */
void board_take(struct Board *board, int pos);

// Printing
// --------

/**
 * Prints the public view of the board: the value of known cards, and the
 * state of the other positions
 *
 * @param board  The board to print
 * @effect       Writes the public board state to `stdout`
 */
void board_print(const struct Board *board);

#endif

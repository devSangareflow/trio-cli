// Game
//
// The state of a game of Trio (players, current player, board and current
// turn), the rules that make it evolve and the validation of its
// consistency.

#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#include "board.h"
#include "player.h"
#include "turn.h"

// Constants
// ---------

// The number of players
#define NUM_PLAYERS 3

// Types
// -----

// The state of a game
struct Game {
  // The players
  struct Player players[NUM_PLAYERS];
  // The index of the current player
  int current;
  // The board
  struct Board board;
  // The current turn
  struct Turn turn;
};

// Initialization
// --------------

/**
 * Initializes a game: first player's turn, hidden board, no action in the
 * current turn, and players without cards
 *
 * @param game  The game to initialize
 */
void game_init(struct Game *game);

/**
 * Releases the resources of a game, namely those of its players
 *
 * @param game  The game to release
 */
void game_free(struct Game *game);

/**
 * Sets the current player of a game
 *
 * @param game  The game to update
 * @param p     The index of the current player (0=a, 1=b, 2=c)
 */
void game_set_current(struct Game *game, int p);

// Actions
// -------

/**
 * Reveals a player's lowest or highest card as an action of the current
 * turn, and resolves the action
 *
 * @param game       The game to update
 * @param p          The index of the player whose card is revealed
 * @param is_lowest  true to reveal the lowest card, false the highest one
 */
void game_reveal_card(struct Game *game, int p, bool is_lowest);

/**
 * Flips a card of the board as an action of the current turn, and resolves
 * the action
 *
 * The position must not be taken (see `board_is_taken`).
 *
 * @param game  The game to update
 * @param pos   The 1-based position of the card to flip
 */
void game_flip_card(struct Game *game, int pos);

// Printing
// --------

/**
 * Prints the actions taken in the current turn
 *
 * @param game  The game to print
 * @effect      Writes the current turn's actions to `stdout`
 */
void game_print_turn(const struct Game *game);

/**
 * Prints the winner, or `none` if no trios have been collected yet
 *
 * @param game  The game to print
 * @effect      Writes the winner's name, or `none`, to `stdout`
 */
void game_print_winner(const struct Game *game);

// Validation
// ----------

/**
 * Validates the consistency of a game: player names, values of the cards,
 * actions of the current turn, current player and number of cards
 *
 * @param game  The game to validate
 * @effect      Writes an error message to `stderr` and terminates the
 *              program with exit code 1 on the first inconsistency found
 *              (see the `report_*` functions); otherwise none
 */
void game_validate(const struct Game *game);

#endif

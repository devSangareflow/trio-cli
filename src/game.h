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
// The flag selecting the `flip` actions (see `game_print_actions`)
#define ACTION_FLIP 0x1
// The flag selecting the `ask` actions (see `game_print_actions`)
#define ACTION_ASK 0x2
// The flag selecting the `show` actions (see `game_print_actions`)
#define ACTION_SHOW 0x4
// The flags selecting all types of actions
#define ACTION_ALL (ACTION_FLIP | ACTION_ASK | ACTION_SHOW)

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

// Queries
// -------

/**
 * Returns true if the card at a position of the board was already flipped
 * during the current turn, in which case it cannot be flipped again before
 * the end of the turn
 *
 * Unlike a taken position (see `board_is_taken`), this restriction only
 * applies to the current turn: a card flipped during a previous turn can be
 * flipped again.
 *
 * @param game  The game
 * @param pos   The 1-based position of the card
 * @return      true if the card was already flipped this turn, false
 *              otherwise
 */
bool game_is_flipped_this_turn(const struct Game *game, int pos);

/**
 * Returns true if a player still has a card that was not revealed during the
 * current turn
 *
 * A player has no card left to reveal when the number of actions of the
 * current turn revealing one of their cards (`<p> lowest` or `<p> highest`)
 * is greater than or equal to the number of cards in their hand.
 *
 * @param game  The game
 * @param p     The index of the player (0=a, 1=b, 2=c)
 * @return      true if the player has a card left to reveal, false otherwise
 */
bool game_has_card_to_reveal(const struct Game *game, int p);

/**
 * Returns true if the current player can flip the card at a position of the
 * board, that is, if it is not taken (see `board_is_taken`) and was not
 * already flipped during the current turn (see `game_is_flipped_this_turn`)
 *
 * @param game  The game
 * @param pos   The 1-based position of the card
 * @return      true if the card can be flipped, false otherwise
 */
bool game_can_flip(const struct Game *game, int pos);

/**
 * Returns true if the current player can ask a player to reveal a card, that
 * is, if the player is not the current player and has a card left to reveal
 * (see `game_has_card_to_reveal`)
 *
 * @param game  The game
 * @param p     The index of the player to ask (0=a, 1=b, 2=c)
 * @return      true if the player can be asked, false otherwise
 */
bool game_can_ask(const struct Game *game, int p);

/**
 * Returns true if the current player can reveal one of their own cards, that
 * is, if they have a card left to reveal (see `game_has_card_to_reveal`)
 *
 * @param game  The game
 * @return      true if the current player can show a card, false otherwise
 */
bool game_can_show(const struct Game *game);

// Actions
// -------

/**
 * Reveals a player's lowest or highest card as an action of the current
 * turn, and resolves the action
 *
 * The player must have a card left to reveal (see
 * `game_has_card_to_reveal`).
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
 * The position must not be taken (see `board_is_taken`) nor already flipped
 * during the current turn (see `game_is_flipped_this_turn`).
 *
 * @param game  The game to update
 * @param pos   The 1-based position of the card to flip
 */
void game_flip_card(struct Game *game, int pos);

// Printing
// --------

/**
 * Prints the actions of the given types that the current player can take,
 * one per line, in the syntax of the corresponding subcommands
 *
 * The `flip` actions are printed first, by increasing position, then the
 * `ask` actions, by player (`a`, `b`, `c`) and then by direction (`lowest`
 * before `highest`), and finally the `show` actions (`lowest` before
 * `highest`). An action is printed only if its type is selected and if it is
 * possible (see `game_can_flip`, `game_can_ask` and `game_can_show`).
 *
 * @param game   The game to print
 * @param types  The types of actions to print, as a combination of the
 *               `ACTION_FLIP`, `ACTION_ASK` and `ACTION_SHOW` flags (for
 *               instance `ACTION_ALL`)
 * @effect       Writes the possible actions of the selected types of the
 *               current player to `stdout`, if any
 */
void game_print_actions(const struct Game *game, int types);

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

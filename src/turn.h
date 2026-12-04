// Turn
//
// The actions taken during the current turn. Each action is stored as text,
// in the format used by TRIO streams:
//
// - `<a|b|c> <lowest|highest>`: a player reveals their lowest or highest
//   card (`ask` or `show` subcommands)
// - `board <1-9>`: a card of the board is flipped (`flip` subcommand)

#ifndef TURN_H
#define TURN_H

#include <stdbool.h>

// Constants
// ---------

// The maximum length of an action, including the terminating null character
#define MAX_ACTION_LENGTH 50
// The maximum number of actions in a turn (the third one ends the turn)
#define MAX_TURN_ACTIONS 3

// Types
// -----

// The state of the current turn
struct Turn {
  // The number of actions taken this turn
  int num_actions;
  // The actions taken this turn
  char actions[MAX_TURN_ACTIONS][MAX_ACTION_LENGTH];
};

// Initialization
// --------------

/**
 * Initializes an empty turn
 *
 * @param turn  The turn to initialize
 */
void turn_init(struct Turn *turn);

/**
 * Adds an action to a turn, as is, truncating it to `MAX_ACTION_LENGTH - 1`
 * characters
 *
 * @param turn    The turn to update
 * @param action  The action
 */
void turn_add_action(struct Turn *turn, const char *action);

/**
 * Adds an action revealing a player's lowest or highest card to a turn
 *
 * @param turn       The turn to update
 * @param p          The index of the player (0=a, 1=b, 2=c)
 * @param is_lowest  true if the lowest card is revealed, false otherwise
 */
void turn_add_reveal(struct Turn *turn, int p, bool is_lowest);

/**
 * Adds an action flipping a card of the board to a turn
 *
 * @param turn  The turn to update
 * @param pos   The 1-based position of the flipped card
 */
void turn_add_flip(struct Turn *turn, int pos);

// Queries
// -------

/**
 * Returns true if an action follows one of the two formats of an action
 *
 * @param action  The action
 * @return        true if the action is valid, false otherwise
 */
bool turn_is_valid_action(const char *action);

/**
 * Returns true if an action flips a card of the board
 *
 * @param action  The action
 * @return        true if the action is of the form `board <1-9>`, false
 *                otherwise
 */
bool turn_is_flip(const char *action);

/**
 * Returns the position of the card flipped by an action
 *
 * @param action  The action, of the form `board <1-9>`
 * @return        The 1-based position
 */
int turn_flip_position(const char *action);

/**
 * Returns the index of the player whose card is revealed by an action
 *
 * @param action  The action
 * @return        The index of the player (0=a, 1=b, 2=c), or -1 if the
 *                action does not reveal a player's card
 */
int turn_reveal_player(const char *action);

/**
 * Returns true if an action reveals a player's lowest card
 *
 * @param action  The action, of the form `<a|b|c> <lowest|highest>`
 * @return        true for the lowest card, false for the highest one
 */
bool turn_reveal_is_lowest(const char *action);

/**
 * Returns the number of actions preceding an action of a turn that are
 * identical to it
 *
 * For an action revealing a player's card, it is the rank of the revealed
 * card from that end of the hand.
 *
 * @param turn   The turn
 * @param index  The index of the action in the turn
 * @return       The number of identical previous actions
 */
int turn_rank(const struct Turn *turn, int index);

/**
 * Returns the number of actions of a turn that are identical to one of them,
 * including itself
 *
 * @param turn   The turn
 * @param index  The index of the action in the turn
 * @return       The number of identical actions
 */
int turn_count(const struct Turn *turn, int index);

/**
 * Returns true if a card of the board at a given position was flipped by one
 * of the actions of a turn
 *
 * @param turn  The turn
 * @param pos   The 1-based position of the card
 * @return      true if an action of the form `board <pos>` was taken during
 *              the turn, false otherwise
 */
bool turn_has_flip(const struct Turn *turn, int pos);

/**
 * Returns the number of actions of a turn that reveal one of a player's
 * cards, whether the lowest or the highest one
 *
 * @param turn  The turn
 * @param p     The index of the player (0=a, 1=b, 2=c)
 * @return      The number of actions of the form `<p> lowest` or
 *              `<p> highest` taken during the turn
 */
int turn_count_reveals(const struct Turn *turn, int p);

#endif

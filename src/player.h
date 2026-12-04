// Player
//
// The state of a single player: name, hand, collected trios and number of
// publicly known cards at each end of the hand.

#ifndef PLAYER_H
#define PLAYER_H

#include <stdbool.h>

// Constants
// ---------

// The maximum number of cards in a player's hand
#define MAX_HAND_SIZE 9
// The maximum number of trios a player can collect
#define MAX_TRIOS 3

// Types
// -----

// The state of a single player
struct Player {
  // The player's name, dynamically allocated (NULL if not set yet)
  char *name;
  // The number of trios collected
  int num_trios;
  // The values of collected trios
  int trios[MAX_TRIOS];
  // The number of cards in hand
  int hand_size;
  // The cards in hand
  int hand[MAX_HAND_SIZE];
  // The number of known lowest cards
  int known_lowest;
  // The number of known highest cards
  int known_highest;
};

// Initialization
// --------------

/**
 * Initializes a player with no name, no card, no trio and no known card
 *
 * @param player  The player to initialize
 */
void player_init(struct Player *player);

/**
 * Releases the resources of a player
 *
 * The player has no name afterwards, so it can safely be released again.
 *
 * @param player  The player to release
 */
void player_free(struct Player *player);

/**
 * Sets the name of a player to a dynamically allocated copy of a name, of
 * exactly the length of the name, releasing the previous name, if any
 *
 * @param player  The player to update
 * @param name    The name (not necessarily null-terminated)
 * @param length  The number of characters of the name
 * @return        true if the name was set, false if the memory could not be
 *                allocated, in which case the previous name is left unchanged
 */
bool player_set_name(struct Player *player, const char *name, int length);

/**
 * Sets the collected trios of a player, in the given order
 *
 * @param player     The player to update
 * @param trios      The trio values
 * @param num_trios  The number of trio values (at most `MAX_TRIOS`)
 */
void player_set_trios(struct Player *player, const int *trios, int num_trios);

/**
 * Sets the hand of a player, in the given order
 *
 * @param player     The player to update
 * @param hand       The card values
 * @param hand_size  The number of cards (at most `MAX_HAND_SIZE`)
 */
void player_set_hand(struct Player *player, const int *hand, int hand_size);

/**
 * Sets the number of publicly known cards at one end of a player's hand
 *
 * @param player     The player to update
 * @param is_lowest  true for the lowest cards, false for the highest ones
 * @param count      The number of known cards
 */
void player_set_known(struct Player *player, bool is_lowest, int count);

// Queries
// -------

/**
 * Returns the card of a player at the given rank from one end of the hand
 *
 * @param player     The player
 * @param is_lowest  true to count from the lowest card, false from the highest
 * @param rank       The 0-based rank (0 is the lowest or highest card)
 * @return           The card value, or 0 if the hand has no card at this rank
 */
int player_card(const struct Player *player, bool is_lowest, int rank);

/**
 * Searches a player's trios for a value outside the range 1-12
 *
 * @param player  The player
 * @param value   Set to the first invalid value, if any
 * @return        true if an invalid value was found, false otherwise
 */
bool player_find_invalid_trios_value(const struct Player *player, int *value);

/**
 * Returns true if a player's trios are sorted in ascending order
 *
 * @param player  The player
 * @return        true if the trios are sorted, false otherwise
 */
bool player_are_trios_sorted(const struct Player *player);

/**
 * Searches a player's hand for a value outside the range 1-12
 *
 * @param player  The player
 * @param value   Set to the first invalid value, if any
 * @return        true if an invalid value was found, false otherwise
 */
bool player_find_invalid_hand_value(const struct Player *player, int *value);

/**
 * Returns true if a player's hand is sorted in ascending order
 *
 * @param player  The player
 * @return        true if the hand is sorted, false otherwise
 */
bool player_is_hand_sorted(const struct Player *player);

/**
 * Returns the number of cards of a given value in a player's hand
 *
 * @param player  The player
 * @param value   The card value
 * @return        The number of cards of this value in the hand
 */
int player_count_in_hand(const struct Player *player, int value);

/**
 * Returns the number of collected trios of a given value of a player
 *
 * @param player  The player
 * @param value   The trio value
 * @return        The number of collected trios of this value
 */
int player_count_trios(const struct Player *player, int value);

// Actions
// -------

/**
 * Makes one more card publicly known at one end of a player's hand
 *
 * @param player     The player to update
 * @param is_lowest  true for the lowest cards, false for the highest ones
 */
void player_reveal_card(struct Player *player, bool is_lowest);

/**
 * Removes cards collected in a trio from one end of a player's hand
 *
 * The known-card count at that end decreases by as many cards as were
 * removed, since the remaining known cards stay known, but never drops below
 * 0.
 *
 * @param player     The player to update
 * @param is_lowest  true to remove the lowest cards, false the highest ones
 * @param count      The number of cards to remove
 */
void player_remove_cards(struct Player *player, bool is_lowest, int count);

/**
 * Adds a trio value to a player's trios, keeping them sorted
 *
 * @param player  The player to update
 * @param value   The trio value to add
 */
void player_add_trio(struct Player *player, int value);

// Printing
// --------

/**
 * Prints the name of a player
 *
 * @param player  The player to print
 * @effect        Writes the player's name to `stdout`
 */
void player_print_name(const struct Player *player);

/**
 * Prints the trios of a player
 *
 * @param player  The player to print
 * @effect        Writes the player's collected trios to `stdout`
 */
void player_print_trios(const struct Player *player);

/**
 * Prints the score of a player
 *
 * @param player  The player to print
 * @effect        Writes the player's score to `stdout`
 */
void player_print_score(const struct Player *player);

/**
 * Prints the hand of a player
 *
 * @param player  The player to print
 * @effect        Writes the player's hand to `stdout`
 */
void player_print_hand(const struct Player *player);

/**
 * Prints the publicly known cards of a player
 *
 * @param player  The player to print
 * @effect        Writes the player's publicly known cards to `stdout`
 */
void player_print_known(const struct Player *player);

#endif

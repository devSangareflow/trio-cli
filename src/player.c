#include "player.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Initialization
// --------------

void player_init(struct Player *player) {
  player->name = NULL;
  player->num_trios = 0;
  player->hand_size = 0;
  player->known_lowest = 0;
  player->known_highest = 0;
}

void player_free(struct Player *player) {
  free(player->name);
  player->name = NULL;
}

bool player_set_name(struct Player *player, const char *name, int length) {
  char *copy = malloc(length + 1);
  if (copy == NULL) return false;
  memcpy(copy, name, length);
  copy[length] = '\0';
  free(player->name);
  player->name = copy;
  return true;
}

void player_set_trios(struct Player *player, const int *trios, int num_trios) {
  player->num_trios = num_trios;
  for (int t = 0; t < num_trios; t++)
    player->trios[t] = trios[t];
}

void player_set_hand(struct Player *player, const int *hand, int hand_size) {
  player->hand_size = hand_size;
  for (int c = 0; c < hand_size; c++)
    player->hand[c] = hand[c];
}

void player_set_known(struct Player *player, bool is_lowest, int count) {
  if (is_lowest)
    player->known_lowest = count;
  else
    player->known_highest = count;
}

// Queries
// -------

int player_card(const struct Player *player, bool is_lowest, int rank) {
  int sz = player->hand_size;
  if (rank >= sz) return 0;
  return is_lowest ? player->hand[rank] : player->hand[sz - 1 - rank];
}

/**
 * Searches values for one outside the range 1-12
 *
 * @param values      The values to search
 * @param num_values  The number of values
 * @param value       Set to the first invalid value, if any
 * @return            true if an invalid value was found, false otherwise
 */
static bool player_find_invalid_value(const int *values, int num_values,
                                      int *value) {
  for (int i = 0; i < num_values; i++) {
    if (values[i] < 1 || values[i] > 12) {
      *value = values[i];
      return true;
    }
  }
  return false;
}

/**
 * Returns true if values are sorted in ascending order
 *
 * @param values      The values to check
 * @param num_values  The number of values
 * @return            true if the values are sorted, false otherwise
 */
static bool player_are_sorted(const int *values, int num_values) {
  for (int i = 1; i < num_values; i++)
    if (values[i] < values[i - 1])
      return false;
  return true;
}

bool player_find_invalid_trios_value(const struct Player *player, int *value) {
  return player_find_invalid_value(player->trios, player->num_trios, value);
}

bool player_are_trios_sorted(const struct Player *player) {
  return player_are_sorted(player->trios, player->num_trios);
}

bool player_find_invalid_hand_value(const struct Player *player, int *value) {
  return player_find_invalid_value(player->hand, player->hand_size, value);
}

bool player_is_hand_sorted(const struct Player *player) {
  return player_are_sorted(player->hand, player->hand_size);
}

int player_count_in_hand(const struct Player *player, int value) {
  int count = 0;
  for (int c = 0; c < player->hand_size; c++)
    if (player->hand[c] == value)
      ++count;
  return count;
}

int player_count_trios(const struct Player *player, int value) {
  int count = 0;
  for (int t = 0; t < player->num_trios; t++)
    if (player->trios[t] == value)
      ++count;
  return count;
}

// Actions
// -------

void player_reveal_card(struct Player *player, bool is_lowest) {
  if (is_lowest)
    ++player->known_lowest;
  else
    ++player->known_highest;
}

/**
 * Returns the known-card count remaining after collecting `count` cards from
 * that end of the hand: cards that were counted as known are now gone, but
 * any further known cards shift into view and stay known, so the count never
 * drops below 0
 *
 * @param known  The known-card count before collection
 * @param count  The number of cards collected from that end of the hand
 * @return       The known-card count after collection
 */
static int player_collected_known_count(int known, int count) {
  return known > count ? known - count : 0;
}

void player_remove_cards(struct Player *player, bool is_lowest, int count) {
  player->hand_size -= count;
  if (is_lowest) {
    for (int c = 0; c < player->hand_size; c++)
      player->hand[c] = player->hand[c + count];
    player->known_lowest =
        player_collected_known_count(player->known_lowest, count);
  } else {
    player->known_highest =
        player_collected_known_count(player->known_highest, count);
  }
}

void player_add_trio(struct Player *player, int value) {
  int i = player->num_trios;
  while (i > 0 && player->trios[i - 1] > value) {
    player->trios[i] = player->trios[i - 1];
    --i;
  }
  player->trios[i] = value;
  ++player->num_trios;
}

// Printing
// --------

void player_print_name(const struct Player *player) {
  printf("%s\n", player->name);
}

void player_print_trios(const struct Player *player) {
  if (player->num_trios == 0) {
    printf("%s: none\n", player->name);
  } else {
    printf("%s:", player->name);
    for (int t = 0; t < player->num_trios; t++)
      printf(" %d", player->trios[t]);
    printf("\n");
  }
}

void player_print_score(const struct Player *player) {
  printf("%s: %d\n", player->name, player->num_trios);
}

void player_print_hand(const struct Player *player) {
  for (int c = 0; c < player->hand_size; c++) {
    if (c > 0) printf(" ");
    printf("%d", player->hand[c]);
  }
  printf("\n");
}

/**
 * Prints the known lowest or highest cards of a player
 *
 * @param player  The player to print from
 * @param label   `lowest` or `highest`
 * @param count   The number of known cards
 * @param start   The starting index in the hand
 * @effect        Writes to `stdout`, without a trailing newline
 */
static void player_print_known_cards(const struct Player *player,
                                     const char *label, int count, int start) {
  if (count == 1) {
    printf("%s card is %d", label, player->hand[start]);
  } else {
    printf("%s cards are", label);
    for (int c = 0; c < count; c++)
      printf(" %d", player->hand[start + c]);
  }
}

void player_print_known(const struct Player *player) {
  int lo = player->known_lowest;
  int hi = player->known_highest;
  printf("%s: ", player->name);
  if (lo == 0 && hi == 0) {
    printf("no known card\n");
  } else if (lo > 0 && hi == 0) {
    player_print_known_cards(player, "lowest", lo, 0);
    printf("\n");
  } else if (lo == 0 && hi > 0) {
    player_print_known_cards(player, "highest", hi, player->hand_size - hi);
    printf("\n");
  } else {
    player_print_known_cards(player, "lowest", lo, 0);
    printf(", ");
    player_print_known_cards(player, "highest", hi, player->hand_size - hi);
    printf("\n");
  }
}

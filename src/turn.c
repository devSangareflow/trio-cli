#include "turn.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Initialization
// --------------

void turn_init(struct Turn *turn) {
  turn->num_actions = 0;
}

void turn_add_action(struct Turn *turn, const char *action) {
  snprintf(turn->actions[turn->num_actions], MAX_ACTION_LENGTH, "%s", action);
  ++turn->num_actions;
}

void turn_add_reveal(struct Turn *turn, int p, bool is_lowest) {
  snprintf(turn->actions[turn->num_actions], MAX_ACTION_LENGTH, "%c %s",
           'a' + p, is_lowest ? "lowest" : "highest");
  ++turn->num_actions;
}

void turn_add_flip(struct Turn *turn, int pos) {
  snprintf(turn->actions[turn->num_actions], MAX_ACTION_LENGTH, "board %d",
           pos);
  ++turn->num_actions;
}

// Queries
// -------

bool turn_is_valid_action(const char *action) {
  if ((action[0] >= 'a' && action[0] <= 'c') && action[1] == ' ') {
    return strcmp(action + 2, "lowest") == 0
        || strcmp(action + 2, "highest") == 0;
  }
  if (strncmp(action, "board ", 6) == 0) {
    int pos = action[6] - '0';
    return action[7] == '\0' && pos >= 1 && pos <= 9;
  }
  return false;
}

bool turn_is_flip(const char *action) {
  return strncmp(action, "board ", 6) == 0;
}

int turn_flip_position(const char *action) {
  return action[6] - '0';
}

int turn_reveal_player(const char *action) {
  int p = action[0] - 'a';
  if (p < 0 || p > 2 || action[1] != ' ') return -1;
  return p;
}

bool turn_reveal_is_lowest(const char *action) {
  return strcmp(action + 2, "lowest") == 0;
}

/**
 * Returns true if two actions target the same player and direction (e.g.
 * both `b lowest`)
 *
 * @param a  The first action
 * @param b  The second action
 * @return   true if both actions target the same player and direction, false
 *           otherwise
 */
static bool turn_same_action(const char *a, const char *b) {
  return a[0] == b[0] && strcmp(a + 2, b + 2) == 0;
}

int turn_rank(const struct Turn *turn, int index) {
  int rank = 0;
  for (int i = 0; i < index; i++)
    if (turn_same_action(turn->actions[i], turn->actions[index]))
      ++rank;
  return rank;
}

int turn_count(const struct Turn *turn, int index) {
  int count = 0;
  for (int i = 0; i < turn->num_actions; i++)
    if (turn_same_action(turn->actions[i], turn->actions[index]))
      ++count;
  return count;
}

bool turn_has_flip(const struct Turn *turn, int pos) {
  for (int a = 0; a < turn->num_actions; a++)
    if (turn_is_flip(turn->actions[a])
        && turn_flip_position(turn->actions[a]) == pos)
      return true;
  return false;
}

int turn_count_reveals(const struct Turn *turn, int p) {
  int count = 0;
  for (int a = 0; a < turn->num_actions; a++)
    if (turn_reveal_player(turn->actions[a]) == p)
      ++count;
  return count;
}

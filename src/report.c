#include "report.h"

#include <stdio.h>
#include <stdlib.h>

void report_too_many_args(void) {
  fprintf(stderr, "error: too many arguments\n");
  exit(1);
}

void report_missing_player_key(void) {
  fprintf(stderr, "error: missing player key\n");
  exit(1);
}

void report_invalid_player_key(const char *key) {
  fprintf(stderr, "error: invalid player key '%s'\n", key);
  exit(1);
}

void report_unknown_subcommand(const char *cmd) {
  fprintf(stderr, "error: unknown subcommand '%s'\n", cmd);
  exit(1);
}

void report_missing_option_value(const char *option) {
  fprintf(stderr, "error: missing value for option '%s'\n", option);
  exit(1);
}

void report_invalid_action_type(const char *type, int length) {
  fprintf(stderr, "error: invalid action type '%.*s'\n", length, type);
  exit(1);
}

void report_unknown_option(const char *option) {
  fprintf(stderr, "error: unknown option '%s'\n", option);
  exit(1);
}

void report_missing_field(const char *type, const char *name) {
  fprintf(stderr, "error: missing %s '%s'\n", type, name);
  exit(1);
}

void report_duplicate_field(const char *type, const char *name) {
  fprintf(stderr, "error: duplicate %s '%s'\n", type, name);
  exit(1);
}

void report_wrong_count(const char *label, const char *unit, int n) {
  fprintf(stderr, "error: %s must have exactly %d %s\n", label, n, unit);
  exit(1);
}

void report_wrong_section_key(const char *section, char expected, char got) {
  fprintf(stderr, "error: expected key '%c' in %s section, got '%c'\n",
          expected, section, got);
  exit(1);
}

void report_empty_player_name(int p) {
  fprintf(stderr, "error: player '%c' has an empty name\n", 'a' + p);
  exit(1);
}

void report_duplicate_player_name(const char *name) {
  fprintf(stderr, "error: duplicate player name '%s'\n", name);
  exit(1);
}

void report_invalid_current_key(int c) {
  fprintf(stderr, "error: invalid current player key '%c'\n", 'a' + c);
  exit(1);
}

void report_invalid_board_state_value(char s) {
  fprintf(stderr, "error: invalid board_state value '%c'\n", s);
  exit(1);
}

void report_invalid_board_value(int v) {
  fprintf(stderr, "error: invalid board value %d\n", v);
  exit(1);
}

void report_taken_board_not_in_trios(int pos, int v) {
  fprintf(stderr,
          "error: taken board position %d (value %d) is not in any"
          " player's trios\n", pos, v);
  exit(1);
}

void report_invalid_hand_value(int v) {
  fprintf(stderr, "error: invalid hand value %d\n", v);
  exit(1);
}

void report_hand_not_sorted(int p) {
  fprintf(stderr, "error: hand of player '%c' is not sorted\n", 'a' + p);
  exit(1);
}

void report_invalid_trios_value(int v) {
  fprintf(stderr, "error: invalid trios value %d\n", v);
  exit(1);
}

void report_trios_not_sorted(int p) {
  fprintf(stderr, "error: trios of player '%c' are not sorted\n", 'a' + p);
  exit(1);
}

void report_invalid_known_lowest_value(int v) {
  fprintf(stderr, "error: invalid known lowest value %d\n", v);
  exit(1);
}

void report_known_lowest_exceeds_hand(int p, int lo, int sz) {
  fprintf(stderr,
          "error: known_lowest of player '%c' (%d) exceeds hand size (%d)\n",
          'a' + p, lo, sz);
  exit(1);
}

void report_invalid_known_highest_value(int v) {
  fprintf(stderr, "error: invalid known highest value %d\n", v);
  exit(1);
}

void report_known_highest_exceeds_hand(int p, int hi, int sz) {
  fprintf(stderr,
          "error: known_highest of player '%c' (%d) exceeds hand size (%d)\n",
          'a' + p, hi, sz);
  exit(1);
}

void report_known_missing_lowest(int p) {
  fprintf(stderr, "error: missing 'lowest' for player '%c' in known section\n",
          'a' + p);
  exit(1);
}

void report_known_duplicate_lowest(int p) {
  fprintf(stderr,
          "error: duplicate 'lowest' for player '%c' in known section\n",
          'a' + p);
  exit(1);
}

void report_known_missing_highest(int p) {
  fprintf(stderr,
          "error: missing 'highest' for player '%c' in known section\n",
          'a' + p);
  exit(1);
}

void report_known_duplicate_highest(int p) {
  fprintf(stderr,
          "error: duplicate 'highest' for player '%c' in known section\n",
          'a' + p);
  exit(1);
}

void report_invalid_turn_action(const char *action) {
  fprintf(stderr, "error: invalid turn action '%s'\n", action);
  exit(1);
}

void report_turn_values_mismatch(int v0, int v1) {
  fprintf(stderr,
          "error: turn actions reveal different values (%d and %d)\n",
          v0, v1);
  exit(1);
}

void report_wrong_card_count(int v, int count) {
  fprintf(stderr, "error: value %d appears %d times (expected 3)\n", v, count);
  exit(1);
}

void report_missing_direction(void) {
  fprintf(stderr, "error: missing direction\n");
  exit(1);
}

void report_invalid_direction(const char *dir) {
  fprintf(stderr, "error: invalid direction '%s'\n", dir);
  exit(1);
}

void report_missing_board_position(void) {
  fprintf(stderr, "error: missing board position\n");
  exit(1);
}

void report_invalid_board_position(const char *pos) {
  fprintf(stderr, "error: invalid board position '%s'\n", pos);
  exit(1);
}

void report_board_position_already_taken(int pos) {
  fprintf(stderr, "error: board position %d is already taken\n", pos);
  exit(1);
}

void report_board_position_already_flipped(int pos) {
  fprintf(stderr, "error: board position %d was already flipped this turn\n",
          pos);
  exit(1);
}

void report_player_cannot_ask_self(char player) {
  fprintf(stderr, "error: player '%c' cannot ask themselves\n", player);
  exit(1);
}

void report_no_card_left_to_reveal(char player) {
  fprintf(stderr, "error: player '%c' has no card left to reveal\n", player);
  exit(1);
}

void report_out_of_memory(void) {
  fprintf(stderr, "error: out of memory\n");
  exit(2);
}

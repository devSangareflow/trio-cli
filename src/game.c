#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "board.h"
#include "player.h"
#include "report.h"
#include "turn.h"

// Initialization
// --------------

void game_init(struct Game *game) {
  game->current = 0;
  turn_init(&game->turn);
  board_init(&game->board);
  for (int p = 0; p < NUM_PLAYERS; p++)
    player_init(&game->players[p]);
}

void game_free(struct Game *game) {
  for (int p = 0; p < NUM_PLAYERS; p++)
    player_free(&game->players[p]);
}

void game_set_current(struct Game *game, int p) {
  game->current = p;
}

// Queries
// -------

bool game_is_flipped_this_turn(const struct Game *game, int pos) {
  return turn_has_flip(&game->turn, pos);
}

bool game_has_card_to_reveal(const struct Game *game, int p) {
  return turn_count_reveals(&game->turn, p) < game->players[p].hand_size;
}

bool game_can_flip(const struct Game *game, int pos) {
  return !board_is_taken(&game->board, pos)
      && !game_is_flipped_this_turn(game, pos);
}

bool game_can_ask(const struct Game *game, int p) {
  return p != game->current && game_has_card_to_reveal(game, p);
}

bool game_can_show(const struct Game *game) {
  return game_has_card_to_reveal(game, game->current);
}

// Actions
// -------

/**
 * Returns the card value revealed by an action of the current turn
 *
 * @param game   The game
 * @param index  The index of the action in the current turn
 * @return       The card value revealed by the action
 */
static int game_action_value(const struct Game *game, int index) {
  const char *action = game->turn.actions[index];
  if (turn_is_flip(action))
    return board_card(&game->board, turn_flip_position(action));
  int p = turn_reveal_player(action);
  if (p < 0) return 0;
  return player_card(&game->players[p], turn_reveal_is_lowest(action),
                     turn_rank(&game->turn, index));
}

/**
 * Resolves the three matching actions of the current turn that just formed
 * a trio: clears the board position of each flip, and removes the revealed
 * cards of each reveal from the corresponding player's hand
 *
 * @param game  The game to update
 */
static void game_collect_trio(struct Game *game) {
  for (int i = 0; i < game->turn.num_actions; i++) {
    const char *action = game->turn.actions[i];
    if (turn_is_flip(action)) {
      board_take(&game->board, turn_flip_position(action));
    } else if (turn_rank(&game->turn, i) == 0) {
      player_remove_cards(&game->players[turn_reveal_player(action)],
                          turn_reveal_is_lowest(action),
                          turn_count(&game->turn, i));
    }
  }
}

/**
 * Ends the current turn: clears the recorded actions and advances to the
 * next player
 *
 * @param game  The game to update
 */
static void game_end_turn(struct Game *game) {
  turn_init(&game->turn);
  game->current = (game->current + 1) % NUM_PLAYERS;
}

/**
 * Resolves the action that was just added to the current turn
 *
 * The second action ends the turn if its revealed value differs from the
 * first one's. The third action ends the turn either way, after collecting a
 * trio if its revealed value matches the first one's.
 *
 * @param game  The game to update
 * @return      true if a trio was formed, false otherwise
 */
static bool game_resolve_action(struct Game *game) {
  int last = game->turn.num_actions - 1;
  if (last == 0) return false;
  int v0 = game_action_value(game, 0);
  int v = game_action_value(game, last);
  bool forms_trio = last == 2 && v == v0;
  if (forms_trio) {
    game_collect_trio(game);
    player_add_trio(&game->players[game->current], v0);
  }
  if (v != v0 || last == 2)
    game_end_turn(game);
  return forms_trio;
}

void game_reveal_card(struct Game *game, int p, bool is_lowest) {
  turn_add_reveal(&game->turn, p, is_lowest);
  if (!game_resolve_action(game))
    player_reveal_card(&game->players[p], is_lowest);
}

void game_flip_card(struct Game *game, int pos) {
  board_flip(&game->board, pos);
  turn_add_flip(&game->turn, pos);
  game_resolve_action(game);
}

// Printing
// --------

void game_print_actions(const struct Game *game, int types) {
  if (types & ACTION_FLIP) {
    for (int pos = 1; pos <= BOARD_SIZE; pos++)
      if (game_can_flip(game, pos))
        printf("flip %d\n", pos);
  }
  if (types & ACTION_ASK) {
    for (int p = 0; p < NUM_PLAYERS; p++) {
      if (game_can_ask(game, p)) {
        printf("ask %c lowest\n", 'a' + p);
        printf("ask %c highest\n", 'a' + p);
      }
    }
  }
  if ((types & ACTION_SHOW) && game_can_show(game)) {
    printf("show lowest\n");
    printf("show highest\n");
  }
}

void game_print_turn(const struct Game *game) {
  if (game->turn.num_actions == 0) {
    printf("none\n");
  } else {
    for (int a = 0; a < game->turn.num_actions; a++) {
      const char *action = game->turn.actions[a];
      int p = turn_reveal_player(action);
      if (p >= 0)
        printf("%s's %s\n", game->players[p].name, action + 2);
      else
        printf("%s\n", action);
    }
  }
}

void game_print_winner(const struct Game *game) {
  int best = 0;
  for (int p = 1; p < NUM_PLAYERS; p++)
    if (game->players[p].num_trios > game->players[best].num_trios)
      best = p;
  if (game->players[best].num_trios == 0)
    printf("none\n");
  else
    printf("%s\n", game->players[best].name);
}

// Validation
// ----------

/**
 * Validates that all player names are set and non-empty
 *
 * @param game  The game to validate
 * @effect      Terminates the program via `report_empty_player_name` if a name
 *              is missing or empty; otherwise none
 */
static void game_validate_names_not_empty(const struct Game *game) {
  for (int p = 0; p < NUM_PLAYERS; p++)
    if (game->players[p].name == NULL || game->players[p].name[0] == '\0')
      report_empty_player_name(p);
}

/**
 * Validates that all player names are unique
 *
 * @param game  The game to validate
 * @effect      Terminates the program via `report_duplicate_player_name` if
 *              two players share a name; otherwise none
 */
static void game_validate_names_unique(const struct Game *game) {
  for (int p = 0; p < NUM_PLAYERS; p++)
    for (int q = p + 1; q < NUM_PLAYERS; q++)
      if (strcmp(game->players[p].name, game->players[q].name) == 0)
        report_duplicate_player_name(game->players[p].name);
}

/**
 * Validates the states and card values of the board
 *
 * @param game  The game to validate
 * @effect      Terminates the program via `report_invalid_board_state_value`
 *              or `report_invalid_board_value` if a state or a value is
 *              invalid; otherwise none
 */
static void game_validate_board(const struct Game *game) {
  char s;
  int v;
  if (board_find_invalid_state(&game->board, &s))
    report_invalid_board_state_value(s);
  if (board_find_invalid_card(&game->board, &v))
    report_invalid_board_value(v);
}

/**
 * Validates that all trios values are between 1 and 12, and that each
 * player's trios are sorted in ascending order
 *
 * @param game  The game to validate
 * @effect      Terminates the program via `report_invalid_trios_value` or
 *              `report_trios_not_sorted` if a value is invalid or trios are
 *              unsorted; otherwise none
 */
static void game_validate_trios(const struct Game *game) {
  int v;
  for (int p = 0; p < NUM_PLAYERS; p++)
    if (player_find_invalid_trios_value(&game->players[p], &v))
      report_invalid_trios_value(v);
  for (int p = 0; p < NUM_PLAYERS; p++)
    if (!player_are_trios_sorted(&game->players[p]))
      report_trios_not_sorted(p);
}

/**
 * Validates that all hand card values are between 1 and 12, and that each
 * player's hand is sorted in ascending order
 *
 * @param game  The game to validate
 * @effect      Terminates the program via `report_invalid_hand_value` or
 *              `report_hand_not_sorted` if a value is invalid or a hand is
 *              unsorted; otherwise none
 */
static void game_validate_hands(const struct Game *game) {
  int v;
  for (int p = 0; p < NUM_PLAYERS; p++)
    if (player_find_invalid_hand_value(&game->players[p], &v))
      report_invalid_hand_value(v);
  for (int p = 0; p < NUM_PLAYERS; p++)
    if (!player_is_hand_sorted(&game->players[p]))
      report_hand_not_sorted(p);
}

/**
 * Validates that all known lowest/highest values are between 0 and 2
 * and do not exceed the player's hand size
 *
 * @param game  The game to validate
 * @effect      Terminates the program via one of the known-value `report_*`
 *              functions if a value is invalid; otherwise none
 */
static void game_validate_known(const struct Game *game) {
  for (int p = 0; p < NUM_PLAYERS; p++) {
    int lo = game->players[p].known_lowest;
    int hi = game->players[p].known_highest;
    int sz = game->players[p].hand_size;
    if (lo < 0 || lo > 2)
      report_invalid_known_lowest_value(lo);
    else if (lo > sz)
      report_known_lowest_exceeds_hand(p, lo, sz);
    if (hi < 0 || hi > 2)
      report_invalid_known_highest_value(hi);
    else if (hi > sz)
      report_known_highest_exceeds_hand(p, hi, sz);
  }
}

/**
 * Validates the format of each action of the current turn, then that the
 * first two actions reveal cards of the same value
 *
 * @param game  The game to validate
 * @effect      Terminates the program via `report_invalid_turn_action` or
 *              `report_turn_values_mismatch` if an action is invalid or the
 *              two actions reveal different values; otherwise none
 */
static void game_validate_turn(const struct Game *game) {
  for (int a = 0; a < game->turn.num_actions; a++)
    if (!turn_is_valid_action(game->turn.actions[a]))
      report_invalid_turn_action(game->turn.actions[a]);
  if (game->turn.num_actions < 2) return;
  int v0 = game_action_value(game, 0);
  int v1 = game_action_value(game, 1);
  if (v0 != v1)
    report_turn_values_mismatch(v0, v1);
}

/**
 * Validates that the current player key is valid
 *
 * @param game  The game to validate
 * @effect      Terminates the program via `report_invalid_current_key` if the
 *              key is invalid; otherwise none
 */
static void game_validate_current(const struct Game *game) {
  if (game->current < 0 || game->current >= NUM_PLAYERS)
    report_invalid_current_key(game->current);
}

/**
 * Validates that each taken board position matches a collected trio value
 *
 * @param game  The game to validate
 * @effect      Terminates the program via `report_taken_board_not_in_trios` if
 *              a collected value isn't in any trios; otherwise none
 */
static void game_validate_taken_positions(const struct Game *game) {
  for (int pos = 1; pos <= BOARD_SIZE; pos++) {
    if (!board_is_taken(&game->board, pos)) continue;
    int v = board_card(&game->board, pos);
    bool found = false;
    for (int p = 0; p < NUM_PLAYERS && !found; p++)
      if (player_count_trios(&game->players[p], v) > 0) found = true;
    if (!found)
      report_taken_board_not_in_trios(pos, v);
  }
}

/**
 * Validates that each card value 1-12 appears exactly 3 times across
 * hands, active board positions, and completed trios
 *
 * @param game  The game to validate
 * @effect      Terminates the program via `report_wrong_card_count` if a
 *              card's count is wrong; otherwise none
 */
static void game_validate_card_counts(const struct Game *game) {
  for (int v = 1; v <= 12; v++) {
    int count = 0;
    for (int p = 0; p < NUM_PLAYERS; p++)
      count += player_count_in_hand(&game->players[p], v);
    for (int pos = 1; pos <= BOARD_SIZE; pos++)
      if (!board_is_taken(&game->board, pos) &&
          board_card(&game->board, pos) == v)
        count++;
    for (int p = 0; p < NUM_PLAYERS; p++)
      count += 3 * player_count_trios(&game->players[p], v);
    if (count != 3)
      report_wrong_card_count(v, count);
  }
}

void game_validate(const struct Game *game) {
  game_validate_names_not_empty(game);
  game_validate_names_unique(game);
  game_validate_board(game);
  game_validate_trios(game);
  game_validate_hands(game);
  game_validate_known(game);
  game_validate_turn(game);
  game_validate_current(game);
  game_validate_taken_positions(game);
  game_validate_card_counts(game);
}

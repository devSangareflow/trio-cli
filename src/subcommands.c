#include "subcommands.h"

#include <stdio.h>
#include <string.h>

#include "board.h"
#include "game.h"
#include "player.h"
#include "report.h"
#include "stream.h"

// Initialization
// --------------

void subcommands_run_init(void) {
  struct Game game;
  stream_read_init(&game);
  stream_print_trio(&game);
  game_free(&game);
}

// Queries
// -------

void subcommands_run_actions(int types) {
  struct Game game;
  stream_read_trio(&game);
  game_print_actions(&game, types);
  game_free(&game);
}

void subcommands_run_board(void) {
  struct Game game;
  stream_read_trio(&game);
  board_print(&game.board);
  game_free(&game);
}

void subcommands_run_current(void) {
  struct Game game;
  stream_read_trio(&game);
  player_print_name(&game.players[game.current]);
  game_free(&game);
}

void subcommands_run_hand(char key) {
  struct Game game;
  stream_read_trio(&game);
  player_print_hand(&game.players[key - 'a']);
  game_free(&game);
}

void subcommands_run_known(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < NUM_PLAYERS; p++)
    player_print_known(&game.players[p]);
  game_free(&game);
}

void subcommands_run_players(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < NUM_PLAYERS; p++)
    player_print_name(&game.players[p]);
  game_free(&game);
}

void subcommands_run_score(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < NUM_PLAYERS; p++)
    player_print_score(&game.players[p]);
  game_free(&game);
}

void subcommands_run_trios(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < NUM_PLAYERS; p++)
    player_print_trios(&game.players[p]);
  game_free(&game);
}

void subcommands_run_turn(void) {
  struct Game game;
  stream_read_trio(&game);
  game_print_turn(&game);
  game_free(&game);
}

void subcommands_run_validate(void) {
  struct Game game;
  stream_read_trio(&game);
  printf("valid\n");
  game_free(&game);
}

void subcommands_run_view(char key) {
  struct Game game;
  stream_read_trio(&game);
  stream_print_view(&game, key - 'a');
  game_free(&game);
}

void subcommands_run_winner(void) {
  struct Game game;
  stream_read_trio(&game);
  game_print_winner(&game);
  game_free(&game);
}

// Actions
// -------

void subcommands_run_ask(char key, const char *direction) {
  struct Game game;
  stream_read_trio(&game);
  if (key - 'a' == game.current)
    report_player_cannot_ask_self(key);
  if (!game_has_card_to_reveal(&game, key - 'a'))
    report_no_card_left_to_reveal(key);
  game_reveal_card(&game, key - 'a', strcmp(direction, "lowest") == 0);
  stream_print_trio(&game);
  game_free(&game);
}

void subcommands_run_flip(int pos) {
  struct Game game;
  stream_read_trio(&game);
  if (board_is_taken(&game.board, pos))
    report_board_position_already_taken(pos);
  if (game_is_flipped_this_turn(&game, pos))
    report_board_position_already_flipped(pos);
  game_flip_card(&game, pos);
  stream_print_trio(&game);
  game_free(&game);
}

void subcommands_run_show(const char *direction) {
  struct Game game;
  stream_read_trio(&game);
  if (!game_has_card_to_reveal(&game, game.current))
    report_no_card_left_to_reveal('a' + game.current);
  game_reveal_card(&game, game.current, strcmp(direction, "lowest") == 0);
  stream_print_trio(&game);
  game_free(&game);
}

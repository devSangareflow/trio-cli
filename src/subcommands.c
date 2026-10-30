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
}

// Queries
// -------

void subcommands_run_board(void) {
  struct Game game;
  stream_read_trio(&game);
  board_print(&game.board);
}

void subcommands_run_current(void) {
  struct Game game;
  stream_read_trio(&game);
  player_print_name(&game.players[game.current]);
}

void subcommands_run_hand(char key) {
  struct Game game;
  stream_read_trio(&game);
  player_print_hand(&game.players[key - 'a']);
}

void subcommands_run_known(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < 3; p++)
    player_print_known(&game.players[p]);
}

void subcommands_run_players(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < 3; p++)
    player_print_name(&game.players[p]);
}

void subcommands_run_score(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < 3; p++)
    player_print_score(&game.players[p]);
}

void subcommands_run_trios(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < 3; p++)
    player_print_trios(&game.players[p]);
}

void subcommands_run_turn(void) {
  struct Game game;
  stream_read_trio(&game);
  game_print_turn(&game);
}

int subcommands_run_validate(void) {
  struct Game game;
  stream_read_trio(&game);
  printf("valid\n");
  return 0;
}

void subcommands_run_view(char key) {
  struct Game game;
  stream_read_trio(&game);
  stream_print_view(&game, key - 'a');
}

void subcommands_run_winner(void) {
  struct Game game;
  stream_read_trio(&game);
  game_print_winner(&game);
}

// Actions
// -------

void subcommands_run_ask(char player, const char *direction) {
  struct Game game;
  stream_read_trio(&game);
  if (player - 'a' == game.current)
    report_player_cannot_ask_self(player);
  game_reveal_card(&game, player - 'a', strcmp(direction, "lowest") == 0);
  stream_print_trio(&game);
}

void subcommands_run_flip(int pos) {
  struct Game game;
  stream_read_trio(&game);
  if (board_is_taken(&game.board, pos))
    report_board_position_already_taken(pos);
  game_flip_card(&game, pos);
  stream_print_trio(&game);
}

void subcommands_run_show(const char *direction) {
  struct Game game;
  stream_read_trio(&game);
  game_reveal_card(&game, game.current, strcmp(direction, "lowest") == 0);
  stream_print_trio(&game);
}

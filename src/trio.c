#include <stdio.h>
#include <string.h>

#include "board.h"
#include "game.h"
#include "player.h"
#include "report.h"
#include "stream.h"

// Help
// ----

/**
 * Prints the help message
 *
 * @effect  Writes the usage message to `stdout`
 */
void print_help(void) {
  printf("Usage: trio [<subcommand>]\n");
  printf("\n");
  printf("Reads a stream (either INIT or TRIO) from stdin and\n");
  printf("reports a result on stdout.\n");
  printf("If no subcommand is provided, this help is printed.\n");
  printf("\n");
  printf("Subcommands:\n");
  printf("  ask <a|b|c> <lowest|highest>  ask a player to reveal a card\n");
  printf("  board        print the board\n");
  printf("  current      print the current player\n");
  printf("  flip <1-9>   flip a board card\n");
  printf("  hand <a|b|c> print the hand of a player\n");
  printf("  help         print this help\n");
  printf("  init         generate a TRIO stream from an INIT stream\n");
  printf("  known        print the known cards per player\n");
  printf("  players      print the players\n");
  printf("  score        print the scores\n");
  printf("  show <lowest|highest>  reveal the current player's own card\n");
  printf("  trios        print the collected trios\n");
  printf("  turn         print the current turn actions\n");
  printf("  validate     validate a TRIO stream\n");
  printf("  view <a|b|c> generate a VIEW stream for a player\n");
  printf("  winner       print the winner\n");
}

// Subcommands
// -----------

/**
 * Runs the ask subcommand
 *
 * @param player     The player key to ask (a, b, or c)
 * @param direction  The direction to reveal ("lowest" or "highest")
 * @effect           Reads a TRIO stream from `stdin` and writes the result to
 *                   `stdout`; terminates the program if the player asks
 *                   themselves
 */
void run_ask(char player, const char *direction) {
  struct Game game;
  stream_read_trio(&game);
  if (player - 'a' == game.current)
    report_player_cannot_ask_self(player);
  game_reveal_card(&game, player - 'a', strcmp(direction, "lowest") == 0);
  stream_print_trio(&game);
}

/**
 * Runs the show subcommand
 *
 * @param direction  The direction to reveal ("lowest" or "highest")
 * @effect           Reads a TRIO stream from `stdin` and writes the result to
 *                   `stdout`
 */
void run_show(const char *direction) {
  struct Game game;
  stream_read_trio(&game);
  game_reveal_card(&game, game.current, strcmp(direction, "lowest") == 0);
  stream_print_trio(&game);
}

/**
 * Runs the flip subcommand
 *
 * @param pos  The 1-based board position to flip
 * @effect     Reads a TRIO stream from `stdin` and writes the result to
 *             `stdout`; terminates the program if the position is taken
 */
void run_flip(int pos) {
  struct Game game;
  stream_read_trio(&game);
  if (board_is_taken(&game.board, pos))
    report_board_position_already_taken(pos);
  game_flip_card(&game, pos);
  stream_print_trio(&game);
}

/**
 * Runs the init subcommand
 *
 * @effect  Reads an INIT stream from `stdin` and writes the resulting TRIO
 *          stream to `stdout`
 */
void run_init(void) {
  struct Game game;
  stream_read_init(&game);
  stream_print_trio(&game);
}

/**
 * Runs the validate subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes `valid` to `stdout`
 * @return  0 if valid, 1 otherwise
 */
int run_validate(void) {
  struct Game game;
  stream_read_trio(&game);
  printf("valid\n");
  return 0;
}

/**
 * Runs the known subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes each player's known
 *          cards to `stdout`
 */
void run_known(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < 3; p++)
    player_print_known(&game.players[p]);
}

/**
 * Runs the hand subcommand
 *
 * @param key  The player key
 * @effect     Reads a TRIO stream from `stdin` and writes the player's hand to
 *             `stdout`
 */
void run_hand(char key) {
  struct Game game;
  stream_read_trio(&game);
  player_print_hand(&game.players[key - 'a']);
}

/**
 * Runs the view subcommand
 *
 * @param key  The player key
 * @effect     Reads a TRIO stream from `stdin` and writes the corresponding
 *             VIEW stream to `stdout`
 */
void run_view(char key) {
  struct Game game;
  stream_read_trio(&game);
  stream_print_view(&game, key - 'a');
}

/**
 * Runs the winner subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the winner's name to
 *          `stdout`
 */
void run_winner(void) {
  struct Game game;
  stream_read_trio(&game);
  game_print_winner(&game);
}

/**
 * Runs the score subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes each player's score to
 *          `stdout`
 */
void run_score(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < 3; p++)
    player_print_score(&game.players[p]);
}

/**
 * Runs the board subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the board to `stdout`
 */
void run_board(void) {
  struct Game game;
  stream_read_trio(&game);
  board_print(&game.board);
}

/**
 * Runs the players subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes each player's name to
 *          `stdout`
 */
void run_players(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < 3; p++)
    player_print_name(&game.players[p]);
}

/**
 * Runs the current subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the current player's
 *          name to `stdout`
 */
void run_current(void) {
  struct Game game;
  stream_read_trio(&game);
  player_print_name(&game.players[game.current]);
}

/**
 * Runs the turn subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the current turn's
 *          actions to `stdout`
 */
void run_turn(void) {
  struct Game game;
  stream_read_trio(&game);
  game_print_turn(&game);
}

/**
 * Runs the trios subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes each player's collected
 *          trios to `stdout`
 */
void run_trios(void) {
  struct Game game;
  stream_read_trio(&game);
  for (int p = 0; p < 3; p++)
    player_print_trios(&game.players[p]);
}

// CLI
// ---

/**
 * Validates the command-line arguments
 *
 * @param argc  The number of arguments
 * @param argv  The arguments
 * @effect      Terminates the program (see the `report_*` functions it calls)
 *              if the arguments are invalid; otherwise none
 * @return      0 if valid, 1 otherwise
 */
int check_args(int argc, char *argv[]) {
  if (argc == 1 || strcmp(argv[1], "help") == 0) {
    if (argc > 2) report_too_many_args();
  } else if (strcmp(argv[1], "hand") == 0 || strcmp(argv[1], "view") == 0) {
    if (argc < 3)
      report_missing_player_key();
    else if (argc > 3)
      report_too_many_args();
    else if (argv[2][0] < 'a' || argv[2][0] > 'c' || argv[2][1] != '\0')
      report_invalid_player_key(argv[2]);
  } else if (strcmp(argv[1], "flip") == 0) {
    if (argc < 3)
      report_missing_board_position();
    else if (argc > 3)
      report_too_many_args();
    else if (argv[2][0] < '1' || argv[2][0] > '9' || argv[2][1] != '\0')
      report_invalid_board_position(argv[2]);
  } else if (strcmp(argv[1], "ask") == 0) {
    if (argc < 3)
      report_missing_player_key();
    else if (argv[2][0] < 'a' || argv[2][0] > 'c' || argv[2][1] != '\0')
      report_invalid_player_key(argv[2]);
    else if (argc < 4)
      report_missing_direction();
    else if (argc > 4)
      report_too_many_args();
    else if (strcmp(argv[3], "lowest") != 0 && strcmp(argv[3], "highest") != 0)
      report_invalid_direction(argv[3]);
  } else if (strcmp(argv[1], "show") == 0) {
    if (argc < 3)
      report_missing_direction();
    else if (argc > 3)
      report_too_many_args();
    else if (strcmp(argv[2], "lowest") != 0 && strcmp(argv[2], "highest") != 0)
      report_invalid_direction(argv[2]);
  } else if (argc > 2) {
    report_too_many_args();
  }
  return 0;
}

/**
 * Dispatches the subcommand to the appropriate run function
 *
 * @param argc  The number of arguments
 * @param argv  The arguments
 * @effect      Runs the requested subcommand, which reads `stdin` and writes
 *              to `stdout` (see the corresponding `run_*` function)
 * @return      0 on success, 1 otherwise
 */
int dispatch(int argc, char *argv[]) {
  if (argc == 1 || strcmp(argv[1], "help") == 0) {
    print_help();
  } else if (strcmp(argv[1], "players") == 0) {
    run_players();
  } else if (strcmp(argv[1], "current") == 0) {
    run_current();
  } else if (strcmp(argv[1], "trios") == 0) {
    run_trios();
  } else if (strcmp(argv[1], "turn") == 0) {
    run_turn();
  } else if (strcmp(argv[1], "board") == 0) {
    run_board();
  } else if (strcmp(argv[1], "score") == 0) {
    run_score();
  } else if (strcmp(argv[1], "winner") == 0) {
    run_winner();
  } else if (strcmp(argv[1], "known") == 0) {
    run_known();
  } else if (strcmp(argv[1], "ask") == 0) {
    run_ask(argv[2][0], argv[3]);
  } else if (strcmp(argv[1], "show") == 0) {
    run_show(argv[2]);
  } else if (strcmp(argv[1], "flip") == 0) {
    run_flip(argv[2][0] - '0');
  } else if (strcmp(argv[1], "hand") == 0) {
    run_hand(argv[2][0]);
  } else if (strcmp(argv[1], "view") == 0) {
    run_view(argv[2][0]);
  } else if (strcmp(argv[1], "init") == 0) {
    run_init();
  } else if (strcmp(argv[1], "validate") == 0) {
    return run_validate();
  } else {
    report_unknown_subcommand(argv[1]);
  }
  return 0;
}

// Main
// ----

/**
 * Main function
 *
 * @param argc  The number of arguments
 * @param argv  The arguments
 * @effect      Runs the program (see `check_args` and `dispatch`)
 */
int main(int argc, char *argv[]) {
  if (check_args(argc, argv) != 0) return 1;
  return dispatch(argc, argv);
}

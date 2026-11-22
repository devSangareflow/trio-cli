#include <stdio.h>
#include <string.h>

#include "report.h"
#include "subcommands.h"

// Help
// ----

/**
 * Prints the help message
 *
 * @effect  Writes the usage message to `stdout`
 */
static void print_help(void) {
  printf("Usage: trio [<subcommand>]\n");
  printf("\n");
  printf("Reads a stream (either INIT or TRIO) from stdin and\n");
  printf("reports a result on stdout.\n");
  printf("If no subcommand is provided, this help is printed.\n");
  printf("\n");
  printf("Subcommands:\n");
  printf("  actions      print the possible actions of the current player\n");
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

// CLI
// ---

/**
 * Validates the command-line arguments
 *
 * @param argc  The number of arguments
 * @param argv  The arguments
 * @effect      Terminates the program (see the `report_*` functions it calls)
 *              if the arguments are invalid; otherwise none
 */
static void check_args(int argc, char *argv[]) {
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
}

/**
 * Dispatches the subcommand to the appropriate run function
 *
 * @param argc  The number of arguments
 * @param argv  The arguments
 * @effect      Runs the requested subcommand, which reads `stdin` and writes
 *              to `stdout` (see the corresponding `subcommands_run_*`
 *              function)
 */
static void dispatch(int argc, char *argv[]) {
  if (argc == 1 || strcmp(argv[1], "help") == 0) {
    print_help();
  } else if (strcmp(argv[1], "players") == 0) {
    subcommands_run_players();
  } else if (strcmp(argv[1], "current") == 0) {
    subcommands_run_current();
  } else if (strcmp(argv[1], "trios") == 0) {
    subcommands_run_trios();
  } else if (strcmp(argv[1], "turn") == 0) {
    subcommands_run_turn();
  } else if (strcmp(argv[1], "board") == 0) {
    subcommands_run_board();
  } else if (strcmp(argv[1], "score") == 0) {
    subcommands_run_score();
  } else if (strcmp(argv[1], "winner") == 0) {
    subcommands_run_winner();
  } else if (strcmp(argv[1], "known") == 0) {
    subcommands_run_known();
  } else if (strcmp(argv[1], "actions") == 0) {
    subcommands_run_actions();
  } else if (strcmp(argv[1], "ask") == 0) {
    subcommands_run_ask(argv[2][0], argv[3]);
  } else if (strcmp(argv[1], "show") == 0) {
    subcommands_run_show(argv[2]);
  } else if (strcmp(argv[1], "flip") == 0) {
    subcommands_run_flip(argv[2][0] - '0');
  } else if (strcmp(argv[1], "hand") == 0) {
    subcommands_run_hand(argv[2][0]);
  } else if (strcmp(argv[1], "view") == 0) {
    subcommands_run_view(argv[2][0]);
  } else if (strcmp(argv[1], "init") == 0) {
    subcommands_run_init();
  } else if (strcmp(argv[1], "validate") == 0) {
    subcommands_run_validate();
  } else {
    report_unknown_subcommand(argv[1]);
  }
}

// Main
// ----

/**
 * Main function
 *
 * @param argc  The number of arguments
 * @param argv  The arguments
 * @effect      Runs the program (see `check_args` and `dispatch`)
 * @return      0, since any error terminates the program with exit code 1
 */
int main(int argc, char *argv[]) {
  check_args(argc, argv);
  dispatch(argc, argv);
  return 0;
}

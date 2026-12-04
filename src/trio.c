#include <stdio.h>
#include <string.h>

#include "game.h"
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
  printf("  actions [-t|--type <types>]\n");
  printf("               print the possible actions of the current player,\n");
  printf("               only of the given types if -t|--type is used\n");
  printf("               (comma-separated list of flip, ask and show)\n");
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
 * Returns the flag of an action type
 *
 * @param type    The action type (not necessarily null-terminated)
 * @param length  The number of characters of the action type
 * @return        The flag of the action type (`ACTION_FLIP`, `ACTION_ASK` or
 *                `ACTION_SHOW`), or 0 if it is not a valid action type
 */
static int action_type_flag(const char *type, int length) {
  if (length == 4 && strncmp(type, "flip", 4) == 0) return ACTION_FLIP;
  if (length == 3 && strncmp(type, "ask", 3) == 0) return ACTION_ASK;
  if (length == 4 && strncmp(type, "show", 4) == 0) return ACTION_SHOW;
  return 0;
}

/**
 * Parses a comma-separated list of action types (e.g. `flip,ask`)
 *
 * A type may appear more than once in the list.
 *
 * @param list  The list of action types
 * @return      The combination of the flags of the action types of the list
 * @effect      Terminates the program via `report_invalid_action_type` on the
 *              first invalid action type of the list, including an empty one
 *              (as in `flip,,ask`); otherwise none
 */
static int parse_action_types(const char *list) {
  int types = 0;
  for (;;) {
    int length = strcspn(list, ",");
    int flag = action_type_flag(list, length);
    if (flag == 0)
      report_invalid_action_type(list, length);
    types |= flag;
    if (list[length] == '\0')
      return types;
    list += length + 1;
  }
}

/**
 * Parses the options of the actions subcommand, from left to right
 *
 * The option `-t|--type` takes a comma-separated list of action types, either
 * as the next argument (`-t flip`, `--type flip`) or attached to the option
 * (`-tflip`, `--type=flip`). It may appear several times, in which case the
 * types of all its occurrences are combined.
 *
 * @param argc  The number of arguments
 * @param argv  The arguments, `argv[1]` being the `actions` subcommand
 * @return      The combination of the flags of the selected action types, or
 *              `ACTION_ALL` if the option does not appear
 * @effect      Terminates the program via `report_missing_option_value`,
 *              `report_invalid_action_type`, `report_unknown_option` or
 *              `report_too_many_args` on the first invalid argument;
 *              otherwise none
 */
static int parse_actions_options(int argc, char *argv[]) {
  int types = 0;
  for (int i = 2; i < argc; i++) {
    const char *arg = argv[i];
    if (strcmp(arg, "-t") == 0 || strcmp(arg, "--type") == 0) {
      if (i + 1 == argc)
        report_missing_option_value("type");
      types |= parse_action_types(argv[++i]);
    } else if (strncmp(arg, "--type=", 7) == 0) {
      types |= parse_action_types(arg + 7);
    } else if (strncmp(arg, "-t", 2) == 0) {
      types |= parse_action_types(arg + 2);
    } else if (arg[0] == '-' && arg[1] != '\0') {
      report_unknown_option(arg);
    } else {
      report_too_many_args();
    }
  }
  return types == 0 ? ACTION_ALL : types;
}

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
  } else if (strcmp(argv[1], "actions") == 0) {
    parse_actions_options(argc, argv);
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
    subcommands_run_actions(parse_actions_options(argc, argv));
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

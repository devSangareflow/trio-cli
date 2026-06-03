#include <stdio.h>
#include <string.h>

// Constants
// ---------

// The maximum length of a line read on stdin
#define MAX_LINE 50
// The maximum length of a player's name
#define MAX_PLAYER_NAME 30

// Types
// -----

// The current section being parsed
enum Section {
  // No section, or an unrecognized section
  SECTION_NONE,
  // The players section
  SECTION_PLAYERS,
  // The trios section
  SECTION_TRIOS,
  // The turn section
  SECTION_TURN,
  // The hands section
  SECTION_HANDS
};

// A game state
struct GameState {
  // The players
  char players[3][MAX_PLAYER_NAME + 1];
  // The index of the current player
  int current;
  // The number of trios collected by each player
  int num_trios[3];
  // The values of trios collected by each player
  int trios[3][3];
  // The number of actions taken in the current turn
  int num_turn;
  // The actions taken in the current turn
  char turn[2][MAX_LINE];
  // The card values on the board
  int board[9];
  // The state of each board position ('?', '_', or 'K')
  char board_state[9];
  // The number of cards in each player's hand
  int hand_sizes[3];
  // The cards in each player's hand
  int hands[3][9];
};

// Parsing
// -------

/**
 * Parses a player line and stores the player's name in the game state
 *
 * @param state  The game state to update
 * @param line   The line to parse
 * @param n      The index of the player
 */
void parse_player_line(struct GameState *state, char *line, int n) {
  char *name = line + 5;
  int len = strlen(name);
  if (len > 0 && name[len - 1] == '\n')
    name[len - 1] = '\0';
  strncpy(state->players[n], name, MAX_PLAYER_NAME);
  state->players[n][MAX_PLAYER_NAME] = '\0';
}

/**
 * Parses a current line and stores the current player index in the game state
 *
 * @param state  The game state to update
 * @param line   The line to parse
 */
void parse_current_line(struct GameState *state, const char *line) {
  state->current = line[9] - 'a';
}

/**
 * Parses a turn action line and stores it in the game state
 *
 * @param state  The game state to update
 * @param line   The line to parse (e.g. "  - a lowest\n")
 */
void parse_turn_line(struct GameState *state, char *line) {
  char *action = line + 4;
  int len = strlen(action);
  if (len > 0 && action[len - 1] == '\n') action[len - 1] = '\0';
  strncpy(state->turn[state->num_turn], action, MAX_LINE - 1);
  state->turn[state->num_turn][MAX_LINE - 1] = '\0';
  state->num_turn++;
}

/**
 * Parses a trios line and stores the trio values in the game state
 *
 * @param state  The game state to update
 * @param line   The line to parse
 * @param n      The index of the player
 */
void parse_trios_line(struct GameState *state, const char *line, int n) {
  state->num_trios[n] = 0;
  const char *p = line + 5;
  int value;
  while (sscanf(p, "%d", &value) == 1) {
    state->trios[n][state->num_trios[n]++] = value;
    while (*p == ' ') p++;
    while (*p >= '0' && *p <= '9') p++;
  }
}

/**
 * Parses the board line and stores the card values in the game state
 *
 * @param state  The game state to update
 * @param line   The line to parse (e.g. "board: 8 3 2 6 9 4 5 10 7\n")
 */
void parse_board_line(struct GameState *state, const char *line) {
  const char *p = line + 7;
  int consumed;
  for (int i = 0; i < 9; i++) {
    sscanf(p, " %d%n", &state->board[i], &consumed);
    p += consumed;
  }
}

/**
 * Parses the board_state line and stores the states in the game state
 *
 * @param state  The game state to update
 * @param line   The line to parse (e.g. "board_state: ? ? _ ? ? K ? ? ?\n")
 */
void parse_board_state_line(struct GameState *state, const char *line) {
  const char *p = line + 13;
  for (int i = 0; i < 9; i++) {
    p += strspn(p, " ");
    state->board_state[i] = *p;
    p++;
  }
}

/**
 * Parses a hand line and stores the card values in the game state
 *
 * @param state  The game state to update
 * @param line   The line to parse (e.g. "  a: 1 1 2 4 6 7 9 11 12\n")
 * @param n      The index of the player
 */
void parse_hand_line(struct GameState *state, const char *line, int n) {
  state->hand_sizes[n] = 0;
  const char *p = line + 5;
  int value, consumed;
  while (sscanf(p, " %d%n", &value, &consumed) == 1) {
    state->hands[n][state->hand_sizes[n]++] = value;
    p += consumed;
  }
}

/**
 * Detects the section header in a line
 *
 * @param line  The line to check
 * @return      The section, or SECTION_NONE if not a header
 */
enum Section detect_section(const char *line) {
  if (strncmp(line, "players:", 8) == 0) return SECTION_PLAYERS;
  if (strncmp(line, "trios:", 6) == 0)   return SECTION_TRIOS;
  if (strncmp(line, "turn:", 5) == 0)    return SECTION_TURN;
  if (strncmp(line, "hands:", 6) == 0)   return SECTION_HANDS;
  return SECTION_NONE;
}

/**
 * Parses an indented line within a section
 *
 * @param state    The game state to update
 * @param section  The current section
 * @param line     The line to parse
 * @param n        The player index counter (incremented for players/trios)
 */
void parse_section_line(struct GameState *state, enum Section section,
                        char *line, int *n) {
  switch (section) {
    case SECTION_PLAYERS: parse_player_line(state, line, (*n)++); break;
    case SECTION_TRIOS:   parse_trios_line(state, line, (*n)++);  break;
    case SECTION_TURN:    parse_turn_line(state, line);           break;
    case SECTION_HANDS:   parse_hand_line(state, line, (*n)++);   break;
    default:                                                      break;
  }
}

/**
 * Reads the game state from stdin
 *
 * @param state  The game state to populate
 */
void read_game_state(struct GameState *state) {
  char line[MAX_LINE];
  enum Section section = SECTION_NONE;
  int n = 0;
  state->current = 0;
  state->num_turn = 0;
  for (int i = 0; i < 3; i++) state->num_trios[i] = 0;
  for (int i = 0; i < 3; i++) state->hand_sizes[i] = 0;
  while (fgets(line, sizeof(line), stdin)) {
    if (line[0] == ' ') {
      parse_section_line(state, section, line, &n);
    } else if (strncmp(line, "current: ", 9) == 0) {
      parse_current_line(state, line);
    } else if (strncmp(line, "board_state: ", 13) == 0) {
      parse_board_state_line(state, line);
    } else if (strncmp(line, "board: ", 7) == 0) {
      parse_board_line(state, line);
    } else {
      section = detect_section(line);
      n = 0;
    }
  }
}

// Printing
// --------

/**
 * Prints a single player
 *
 * @param state  The game state to print from
 * @param n      The index of the player to print
 */
void print_player(const struct GameState *state, int n) {
  printf("%s\n", state->players[n]);
}

/**
 * Prints the name of the current player
 *
 * @param state  The game state to print from
 */
void print_current(const struct GameState *state) {
  printf("%s\n", state->players[state->current]);
}

/**
 * Prints the trios of a single player
 *
 * @param state  The game state to print from
 * @param n      The index of the player
 */
void print_trio(const struct GameState *state, int n) {
  if (state->num_trios[n] == 0) {
    printf("%s: none\n", state->players[n]);
  } else {
    printf("%s:", state->players[n]);
    for (int i = 0; i < state->num_trios[n]; i++)
      printf(" %d", state->trios[n][i]);
    printf("\n");
  }
}

/**
 * Prints the actions taken in the current turn
 *
 * @param state  The game state to print from
 */
void print_turn(const struct GameState *state) {
  if (state->num_turn == 0) {
    printf("none\n");
  } else {
    for (int i = 0; i < state->num_turn; i++) {
      const char *action = state->turn[i];
      if ((action[0] >= 'a' && action[0] <= 'c') && action[1] == ' ')
        printf("%s's %s\n", state->players[action[0] - 'a'], action + 2);
      else
        printf("%s\n", action);
    }
  }
}

/**
 * Prints the score of a single player
 *
 * @param state  The game state to print from
 * @param n      The index of the player
 */
void print_score(const struct GameState *state, int n) {
  printf("%s: %d\n", state->players[n], state->num_trios[n]);
}

/**
 * Prints the winner, or "none" if no trios have been collected yet
 *
 * @param state  The game state to print from
 */
void print_winner(const struct GameState *state) {
  int best = 0;
  for (int i = 1; i < 3; i++)
    if (state->num_trios[i] > state->num_trios[best])
      best = i;
  if (state->num_trios[best] == 0)
    printf("none\n");
  else
    printf("%s\n", state->players[best]);
}

/**
 * Prints the public view of the board
 *
 * @param state  The game state to print from
 */
void print_board(const struct GameState *state) {
  for (int i = 0; i < 9; i++) {
    if (i > 0) printf(" ");
    if (state->board_state[i] == 'K')
      printf("%d", state->board[i]);
    else
      printf("%c", state->board_state[i]);
  }
  printf("\n");
}

/**
 * Prints the hand of a single player
 *
 * @param state  The game state to print from
 * @param n      The index of the player
 */
void print_hand(const struct GameState *state, int n) {
  for (int i = 0; i < state->hand_sizes[n]; i++) {
    if (i > 0) printf(" ");
    printf("%d", state->hands[n][i]);
  }
  printf("\n");
}

// Help
// ----

/**
 * Prints the help message
 */
void print_help(void) {
  printf("Usage: trio [<subcommand>]\n");
  printf("\n");
  printf("Reads a .trio file on stdin and prints the result on stdout.\n");
  printf("If no subcommand is provided, this help is printed.\n");
  printf("\n");
  printf("Subcommands:\n");
  printf("  players  print the players\n");
  printf("  current  print the current player\n");
  printf("  board    print the board\n");
  printf("  trios    print the collected trios\n");
  printf("  score    print the scores\n");
  printf("  winner   print the winner\n");
  printf("  turn        print the current turn actions\n");
  printf("  hand <a|b|c> print the hand of a player\n");
  printf("  help        print this help\n");
}

// Subcommands
// -----------

/**
 * Runs the hand subcommand
 *
 * @param argv  The arguments (argv[2] is the player key)
 */
void run_hand(char *argv[]) {
  struct GameState state;
  read_game_state(&state);
  print_hand(&state, argv[2][0] - 'a');
}

/**
 * Runs the winner subcommand
 */
void run_winner(void) {
  struct GameState state;
  read_game_state(&state);
  print_winner(&state);
}

/**
 * Runs the score subcommand
 */
void run_score(void) {
  struct GameState state;
  read_game_state(&state);
  for (int i = 0; i < 3; i++)
    print_score(&state, i);
}

/**
 * Runs the board subcommand
 */
void run_board(void) {
  struct GameState state;
  read_game_state(&state);
  print_board(&state);
}

/**
 * Runs the players subcommand
 */
void run_players(void) {
  struct GameState state;
  read_game_state(&state);
  for (int i = 0; i < 3; i++)
    print_player(&state, i);
}

/**
 * Runs the current subcommand
 */
void run_current(void) {
  struct GameState state;
  read_game_state(&state);
  print_current(&state);
}

/**
 * Runs the turn subcommand
 */
void run_turn(void) {
  struct GameState state;
  read_game_state(&state);
  print_turn(&state);
}

/**
 * Runs the trios subcommand
 */
void run_trios(void) {
  struct GameState state;
  read_game_state(&state);
  for (int i = 0; i < 3; i++)
    print_trio(&state, i);
}

// Main
// ----

/**
 * Main function
 *
 * @param argc  The number of arguments
 * @param argv  The arguments
 */
int main(int argc, char *argv[]) {
  if (argc > 1 && strcmp(argv[1], "players") == 0)
    run_players();
  else if (argc > 1 && strcmp(argv[1], "current") == 0)
    run_current();
  else if (argc > 1 && strcmp(argv[1], "trios") == 0)
    run_trios();
  else if (argc > 1 && strcmp(argv[1], "turn") == 0)
    run_turn();
  else if (argc > 1 && strcmp(argv[1], "board") == 0)
    run_board();
  else if (argc > 1 && strcmp(argv[1], "score") == 0)
    run_score();
  else if (argc > 1 && strcmp(argv[1], "winner") == 0)
    run_winner();
  else if (argc > 2 && strcmp(argv[1], "hand") == 0)
    run_hand(argv);
  else
    print_help();
  return 0;
}

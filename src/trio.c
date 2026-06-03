#include <stdbool.h>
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

// A game state
struct GameState {
  // The players
  char players[3][MAX_PLAYER_NAME + 1];
  // The index of the current player
  int current;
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
void parse_player_line(struct GameState* state, char* line, int n) {
  char* name = line + 5;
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
void parse_current_line(struct GameState *state, char *line) {
  state->current = line[9] - 'a';
}

/**
 * Reads the game state from stdin
 *
 * @param state  The game state to populate
 */
void read_game_state(struct GameState *state) {
  char line[MAX_LINE];
  bool in_players = false;
  int n = 0;
  state->current = 0;
  while (fgets(line, sizeof(line), stdin)) {
    if (strncmp(line, "players:", 8) == 0) {
      in_players = true;
    } else if (in_players) {
      if (line[0] != ' ') {
        in_players = false;
        if (strncmp(line, "current: ", 9) == 0)
          parse_current_line(state, line);
      } else {
        parse_player_line(state, line, n++);
      }
    } else if (strncmp(line, "current: ", 9) == 0) {
      parse_current_line(state, line);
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
void print_player(struct GameState *state, int n) {
  printf("%c: %s\n", 'a' + n, state->players[n]);
}

/**
 * Prints the name of the current player
 *
 * @param state  The game state to print from
 */
void print_current(struct GameState *state) {
  printf("%s\n", state->players[state->current]);
}

// Subcommands
// -----------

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
  else
    printf("Trio\n");
  return 0;
}

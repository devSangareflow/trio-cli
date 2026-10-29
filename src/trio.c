#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
// ---------

// The maximum length of a line read on stdin
#define MAX_LINE 50
// The maximum length of a player's name
#define MAX_PLAYER_NAME 30

// Types
// -----

// The mandatory fields of a game state
enum Field {
  // The players section
  FIELD_PLAYERS,
  // The current key
  FIELD_CURRENT,
  // The turn section
  FIELD_TURN,
  // The board_state key
  FIELD_BOARD_STATE,
  // The known section
  FIELD_KNOWN,
  // The trios section
  FIELD_TRIOS,
  // The board key
  FIELD_BOARD,
  // The hands section
  FIELD_HANDS,
  // The number of fields (used for array sizing)
  FIELD_COUNT
};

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
  SECTION_HANDS,
  // The known section
  SECTION_KNOWN
};

// The state of a single player
struct PlayerState {
  // The player's name
  char name[MAX_PLAYER_NAME + 1];
  // The number of trios collected
  int num_trios;
  // The values of collected trios
  int trios[3];
  // The number of cards in hand
  int hand_size;
  // The cards in hand
  int hand[9];
  // The number of known lowest cards
  int known_lowest;
  // The number of known highest cards
  int known_highest;
};

// The state of the board
struct BoardState {
  // The card values on the board
  int cards[9];
  // The state of each position ('?', '_', or 'K')
  char state[9];
};

// The state of the current turn
struct TurnState {
  // The number of actions taken this turn
  int num_actions;
  // The actions taken this turn
  char actions[2][MAX_LINE];
};

// The game state
struct GameState {
  // The player states
  struct PlayerState players[3];
  // The index of the current player
  int current;
  // The board state
  struct BoardState board;
  // The current turn state
  struct TurnState turn;
};

// The parsing state (tracks structural properties during parsing)
struct ParsingState {
  // How many times each mandatory field was seen during parsing
  int seen_fields[FIELD_COUNT];
  // Number of entries parsed in the players section
  int num_players_entries;
  // Number of entries parsed in the trios section
  int num_trios_entries;
  // Number of entries parsed in the hands section
  int num_hands_entries;
  // Number of values parsed on the board line
  int num_board_values;
  // Number of values parsed on the board_state line
  int num_board_state_values;
  // Expected key at the position of the first wrong key in players section
  char players_expected_key;
  // First wrong key found in the players section (0 if none)
  char players_wrong_key;
  // Expected key at the position of the first wrong key in trios section
  char trios_expected_key;
  // First wrong key found in the trios section (0 if none)
  char trios_wrong_key;
  // Expected key at the position of the first wrong key in hands section
  char hands_expected_key;
  // First wrong key found in the hands section (0 if none)
  char hands_wrong_key;
  // Number of times 'lowest' appears per player in the known section
  int known_lowest_count[3];
  // Number of times 'highest' appears per player in the known section
  int known_highest_count[3];
};

// The application state (game state + parsing state)
struct AppState {
  // The game state
  struct GameState game;
  // The parsing state
  struct ParsingState parsing;
};

// Initialization
// --------------

/**
 * Initializes the game state to default values
 *
 * @param game  The game state to initialize
 */
void init_game_state(struct GameState *game) {
  game->current = 0;
  game->turn.num_actions = 0;
  for (int c = 0; c < 9; c++)
    game->board.state[c] = '?';
  for (int p = 0; p < 3; p++) {
    game->players[p].num_trios = 0;
    game->players[p].hand_size = 0;
    game->players[p].known_lowest = 0;
    game->players[p].known_highest = 0;
  }
}

/**
 * Initializes the parsing state to default values
 *
 * @param parsing  The parsing state to initialize
 */
void init_parsing_state(struct ParsingState *parsing) {
  for (int f = 0; f < FIELD_COUNT; f++) {
    parsing->seen_fields[f] = 0;
  }
  parsing->num_players_entries = 0;
  parsing->num_trios_entries = 0;
  parsing->num_hands_entries = 0;
  parsing->num_board_values = 0;
  parsing->num_board_state_values = 0;
  parsing->players_expected_key = 0;
  parsing->players_wrong_key = 0;
  parsing->trios_expected_key = 0;
  parsing->trios_wrong_key = 0;
  parsing->hands_expected_key = 0;
  parsing->hands_wrong_key = 0;
  for (int p = 0; p < 3; p++) {
    parsing->known_lowest_count[p] = 0;
    parsing->known_highest_count[p] = 0;
  }
}

// Parsing
// -------

/**
 * Parses a player line and stores the player's name in the game state
 *
 * @param state  The game state to update
 * @param line   The line to parse
 * @param n      The index of the player
 */
void parse_player_line(struct GameState *state, const char *line, int n) {
  const char *name = line + 5;
  int len = strlen(name);
  if (len > 0 && name[len - 1] == '\n') --len;
  len = len < MAX_PLAYER_NAME ? len : MAX_PLAYER_NAME;
  strncpy(state->players[n].name, name, len);
  state->players[n].name[len] = '\0';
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
 * @param line   The line to parse
 */
void parse_turn_line(struct GameState *state, char *line) {
  if (state->turn.num_actions >= 2) return;
  char *action = line + 4;
  int len = strlen(action);
  if (len > 0 && action[len - 1] == '\n') action[len - 1] = '\0';
  int i = state->turn.num_actions;
  strncpy(state->turn.actions[i], action, MAX_LINE - 1);
  state->turn.actions[i][MAX_LINE - 1] = '\0';
  state->turn.num_actions++;
}

/**
 * Parses a trios line and stores the trio values in the game state
 *
 * @param state  The game state to update
 * @param line   The line to parse
 * @param n      The index of the player
 */
void parse_trios_line(struct GameState *state, const char *line, int n) {
  state->players[n].num_trios = 0;
  const char *p = line + 5;
  int value;
  while (sscanf(p, "%d", &value) == 1 && state->players[n].num_trios < 3) {
    state->players[n].trios[state->players[n].num_trios++] = value;
    while (*p == ' ') p++;
    while (*p >= '0' && *p <= '9') p++;
  }
}

/**
 * Returns true if a non-whitespace token remains in the text
 *
 * @param p  The remaining text to check
 * @return   true if a non-whitespace, non-newline character remains
 */
bool has_extra_token(const char *p) {
  p += strspn(p, " ");
  return *p != '\n' && *p != '\0';
}

/**
 * Parses the board line and stores the card values in the app state
 *
 * @param app   The app state to update
 * @param line  The line to parse
 */
void parse_board_line(struct AppState *app, const char *line) {
  const char *p = line + 7;
  int consumed;
  app->parsing.num_board_values = 0;
  for (int c = 0; c < 9; c++) {
    if (sscanf(p, " %d%n",
               &app->game.board.cards[c], &consumed) != 1) break;
    p += consumed;
    app->parsing.num_board_values++;
  }
  if (has_extra_token(p)) app->parsing.num_board_values++;
}

/**
 * Parses the board_state line and stores the states in the app state
 *
 * @param app   The app state to update
 * @param line  The line to parse
 */
void parse_board_state_line(struct AppState *app, const char *line) {
  const char *p = line + 13;
  app->parsing.num_board_state_values = 0;
  for (int c = 0; c < 9; c++) {
    p += strspn(p, " ");
    if (*p == '\n' || *p == '\0') break;
    app->game.board.state[c] = *p;
    p++;
    app->parsing.num_board_state_values++;
  }
  if (has_extra_token(p)) app->parsing.num_board_state_values++;
}

/**
 * Parses a hand line and stores the card values in the game state
 *
 * @param state  The game state to update
 * @param line   The line to parse
 * @param n      The index of the player
 */
void parse_hand_line(struct GameState *state, const char *line, int n) {
  state->players[n].hand_size = 0;
  const char *p = line + 5;
  int value, consumed;
  while (sscanf(p, " %d%n", &value, &consumed) == 1) {
    state->players[n].hand[state->players[n].hand_size++] = value;
    p += consumed;
  }
}

/**
 * Parses a known section line and stores the known counts in the app state
 *
 * @param app   The app state to update
 * @param line  The line to parse
 * @param n     The current player index
 */
void parse_known_line(struct AppState *app, const char *line, int *n) {
  if (line[2] >= 'a' && line[2] <= 'c' && line[3] == ':') {
    *n = line[2] - 'a';
  } else if (strncmp(line + 4, "lowest: ", 8) == 0) {
    app->game.players[*n].known_lowest = line[12] - '0';
    app->parsing.known_lowest_count[*n]++;
  } else if (strncmp(line + 4, "highest: ", 9) == 0) {
    app->game.players[*n].known_highest = line[13] - '0';
    app->parsing.known_highest_count[*n]++;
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
  if (strncmp(line, "known:", 6) == 0)   return SECTION_KNOWN;
  return SECTION_NONE;
}

/**
 * Parses a single player entry line in a player-keyed section
 *
 * @param app           The app state to update
 * @param line          The line to parse
 * @param n             The player index counter
 * @param num_entries   The entry count to increment
 * @param expected_key  The expected key field to update on mismatch
 * @param wrong_key     The wrong key field to update on mismatch
 * @param parse_fn      The parse function to call
 */
void parse_player_section_entry(struct AppState *app, char *line, int *n,
    int *num_entries, char *expected_key, char *wrong_key,
    void (*parse_fn)(struct GameState *, const char *, int)) {
  (*num_entries)++;
  if (*n < 3) {
    if (line[2] != 'a' + *n && !*wrong_key) {
      *expected_key = 'a' + *n;
      *wrong_key = line[2];
    }
    parse_fn(&app->game, line, (*n)++);
  }
}

/**
 * Parses an indented line within a section
 *
 * @param app      The app state to update
 * @param section  The current section
 * @param line     The line to parse
 * @param n        The player index counter
 */
void parse_section_line(struct AppState *app,
                        enum Section section, char *line, int *n) {
  switch (section) {
    case SECTION_PLAYERS:
      parse_player_section_entry(app, line, n,
          &app->parsing.num_players_entries,
          &app->parsing.players_expected_key,
          &app->parsing.players_wrong_key,
          parse_player_line);
      break;
    case SECTION_TRIOS:
      parse_player_section_entry(app, line, n,
          &app->parsing.num_trios_entries,
          &app->parsing.trios_expected_key,
          &app->parsing.trios_wrong_key,
          parse_trios_line);
      break;
    case SECTION_TURN:
      parse_turn_line(&app->game, line);
      break;
    case SECTION_HANDS:
      parse_player_section_entry(app, line, n,
          &app->parsing.num_hands_entries,
          &app->parsing.hands_expected_key,
          &app->parsing.hands_wrong_key,
          parse_hand_line);
      break;
    case SECTION_KNOWN:
      parse_known_line(app, line, n);
      break;
    default:
      break;
  }
}

/**
 * Processes a single line from stdin
 *
 * @param app      The app state to update
 * @param section  The current section (updated when a header is detected)
 * @param line     The line to process
 * @param n        The player index counter
 */
void process_line(struct AppState *app, enum Section *section,
                  char *line, int *n) {
  if (line[0] == ' ') {
    parse_section_line(app, *section, line, n);
  } else if (strncmp(line, "current: ", 9) == 0) {
    parse_current_line(&app->game, line);
    app->parsing.seen_fields[FIELD_CURRENT]++;
  } else if (strncmp(line, "board_state: ", 13) == 0) {
    parse_board_state_line(app, line);
    app->parsing.seen_fields[FIELD_BOARD_STATE]++;
  } else if (strncmp(line, "board: ", 7) == 0) {
    parse_board_line(app, line);
    app->parsing.seen_fields[FIELD_BOARD]++;
  } else {
    *section = detect_section(line);
    switch (*section) {
      case SECTION_PLAYERS:
        app->parsing.seen_fields[FIELD_PLAYERS]++; break;
      case SECTION_TURN:
        app->parsing.seen_fields[FIELD_TURN]++;    break;
      case SECTION_KNOWN:
        app->parsing.seen_fields[FIELD_KNOWN]++;   break;
      case SECTION_TRIOS:
        app->parsing.seen_fields[FIELD_TRIOS]++;   break;
      case SECTION_HANDS:
        app->parsing.seen_fields[FIELD_HANDS]++;   break;
      default: break;
    }
    *n = 0;
  }
}

/**
 * Reads the app state from stdin
 *
 * @param app  The app state to populate
 * @effect     Reads a stream from `stdin`
 */
void read_game_state(struct AppState *app) {
  char line[MAX_LINE];
  enum Section section = SECTION_NONE;
  int n = 0;
  init_game_state(&app->game);
  init_parsing_state(&app->parsing);
  while (fgets(line, sizeof(line), stdin)) {
    process_line(app, &section, line, &n);
  }
}

// Printing
// --------

/**
 * Prints a single player's name
 *
 * @param player  The player state to print from
 * @effect        Writes the player's name to `stdout`
 */
void print_player(const struct PlayerState *player) {
  printf("%s\n", player->name);
}

/**
 * Prints the trios of a single player
 *
 * @param player  The player state to print from
 * @effect        Writes the player's collected trios to `stdout`
 */
void print_trio(const struct PlayerState *player) {
  if (player->num_trios == 0) {
    printf("%s: none\n", player->name);
  } else {
    printf("%s:", player->name);
    for (int t = 0; t < player->num_trios; t++)
      printf(" %d", player->trios[t]);
    printf("\n");
  }
}

/**
 * Prints the actions taken in the current turn
 *
 * @param state  The game state to print from
 * @effect       Writes the current turn's actions to `stdout`
 */
void print_turn(const struct GameState *state) {
  if (state->turn.num_actions == 0) {
    printf("none\n");
  } else {
    for (int a = 0; a < state->turn.num_actions; a++) {
      const char *action = state->turn.actions[a];
      if ((action[0] >= 'a' && action[0] <= 'c') && action[1] == ' ')
        printf("%s's %s\n", state->players[action[0] - 'a'].name, action + 2);
      else
        printf("%s\n", action);
    }
  }
}

/**
 * Prints the score of a single player
 *
 * @param player  The player state to print from
 * @effect        Writes the player's score to `stdout`
 */
void print_score(const struct PlayerState *player) {
  printf("%s: %d\n", player->name, player->num_trios);
}

/**
 * Prints the winner, or "none" if no trios have been collected yet
 *
 * @param state  The game state to print from
 * @effect       Writes the winner's name, or `none`, to `stdout`
 */
void print_winner(const struct GameState *state) {
  int best = 0;
  for (int p = 1; p < 3; p++)
    if (state->players[p].num_trios > state->players[best].num_trios)
      best = p;
  if (state->players[best].num_trios == 0)
    printf("none\n");
  else
    printf("%s\n", state->players[best].name);
}

/**
 * Prints the public view of the board
 *
 * @param board  The board state to print from
 * @effect       Writes the public board state to `stdout`
 */
void print_board(const struct BoardState *board) {
  for (int c = 0; c < 9; c++) {
    if (c > 0) printf(" ");
    if (board->state[c] == 'K')
      printf("%d", board->cards[c]);
    else
      printf("%c", board->state[c]);
  }
  printf("\n");
}

/**
 * Prints the hand of a single player
 *
 * @param player  The player state to print from
 * @effect        Writes the player's hand to `stdout`
 */
void print_hand(const struct PlayerState *player) {
  for (int c = 0; c < player->hand_size; c++) {
    if (c > 0) printf(" ");
    printf("%d", player->hand[c]);
  }
  printf("\n");
}

/**
 * Prints the known lowest or highest cards of a player
 *
 * @param player  The player state to print from
 * @param label   "lowest" or "highest"
 * @param count   The number of known cards
 * @param start   The starting index in the hand
 * @effect        Writes to `stdout`, without a trailing newline
 */
void print_known_cards(const struct PlayerState *player, const char *label,
                       int count, int start) {
  if (count == 1) {
    printf("%s card is %d", label, player->hand[start]);
  } else {
    printf("%s cards are", label);
    for (int c = 0; c < count; c++)
      printf(" %d", player->hand[start + c]);
  }
}

/**
 * Prints the publicly known cards of a single player
 *
 * @param player  The player state to print from
 * @effect        Writes the player's publicly known cards to `stdout`
 */
void print_known(const struct PlayerState *player) {
  int lo = player->known_lowest;
  int hi = player->known_highest;
  printf("%s: ", player->name);
  if (lo == 0 && hi == 0) {
    printf("no known card\n");
  } else if (lo > 0 && hi == 0) {
    print_known_cards(player, "lowest", lo, 0);
    printf("\n");
  } else if (lo == 0 && hi > 0) {
    print_known_cards(player, "highest", hi, player->hand_size - hi);
    printf("\n");
  } else {
    print_known_cards(player, "lowest", lo, 0);
    printf(", ");
    print_known_cards(player, "highest", hi, player->hand_size - hi);
    printf("\n");
  }
}

/**
 * Prints the "players:" section, listing each player's key and name
 *
 * @param game  The game state to print from
 * @effect      Writes the `players:` section to `stdout`
 */
void print_players_section(const struct GameState *game) {
  printf("players:\n");
  for (int p = 0; p < 3; p++)
    printf("  %c: %s\n", 'a' + p, game->players[p].name);
}

/**
 * Prints the "turn:" section, listing the actions taken so far this turn
 *
 * @param game  The game state to print from
 * @effect      Writes the `turn:` section to `stdout`
 */
void print_turn_section(const struct GameState *game) {
  printf("turn:\n");
  for (int a = 0; a < game->turn.num_actions; a++)
    printf("  - %s\n", game->turn.actions[a]);
}

/**
 * Prints the "known:" section, listing each player's known lowest/highest counts
 *
 * @param game  The game state to print from
 * @effect      Writes the `known:` section to `stdout`
 */
void print_known_section(const struct GameState *game) {
  printf("known:\n");
  for (int p = 0; p < 3; p++) {
    printf("  %c:\n", 'a' + p);
    printf("    lowest: %d\n", game->players[p].known_lowest);
    printf("    highest: %d\n", game->players[p].known_highest);
  }
}

/**
 * Prints the "trios:" section, listing each player's collected trio values
 *
 * @param game  The game state to print from
 * @effect      Writes the `trios:` section to `stdout`
 */
void print_trios_section(const struct GameState *game) {
  printf("trios:\n");
  for (int p = 0; p < 3; p++) {
    printf("  %c:", 'a' + p);
    for (int t = 0; t < game->players[p].num_trios; t++)
      printf(" %d", game->players[p].trios[t]);
    printf("\n");
  }
}

/**
 * Prints the "board:" line, listing the value of every card on the board
 *
 * @param board  The board state to print from
 * @effect       Writes the `board:` line to `stdout`
 */
void print_raw_board_line(const struct BoardState *board) {
  printf("board:");
  for (int c = 0; c < 9; c++)
    printf(" %d", board->cards[c]);
  printf("\n");
}

/**
 * Prints the "hands:" section, listing the full hand of each player
 *
 * @param game  The game state to print from
 * @effect      Writes the `hands:` section to `stdout`
 */
void print_raw_hands_section(const struct GameState *game) {
  printf("hands:\n");
  for (int p = 0; p < 3; p++) {
    printf("  %c:", 'a' + p);
    for (int c = 0; c < game->players[p].hand_size; c++)
      printf(" %d", game->players[p].hand[c]);
    printf("\n");
  }
}

/**
 * Prints a full TRIO stream of the current game state to stdout
 *
 * @param game  The game state to print
 * @effect      Writes a full TRIO stream to `stdout`
 */
void print_trio_stream(const struct GameState *game) {
  print_players_section(game);
  printf("current: %c\n", 'a' + game->current);
  print_turn_section(game);
  printf("board_state:");
  for (int c = 0; c < 9; c++)
    printf(" %c", game->board.state[c]);
  printf("\n");
  print_known_section(game);
  print_trios_section(game);
  print_raw_board_line(&game->board);
  print_raw_hands_section(game);
}

/**
 * Prints the "board:" line of a .trio.view stream: revealed cards show their
 * value, while hidden or taken positions show their state symbol ('?' or '_')
 *
 * @param board  The board state to print from
 * @effect       Writes the `board:` line of a VIEW stream to `stdout`
 */
void print_view_board_line(const struct BoardState *board) {
  printf("board:");
  for (int c = 0; c < 9; c++) {
    if (board->state[c] == 'K')
      printf(" %d", board->cards[c]);
    else
      printf(" %c", board->state[c]);
  }
  printf("\n");
}

/**
 * Prints a single player's hand line of a .trio.view stream: the full hand if
 * printed for its own owner, or only the publicly known lowest/highest cards
 * (with '?' for the hidden cards in between) otherwise
 *
 * @param player    The player state to print from
 * @param key       The player's key ('a', 'b', or 'c')
 * @param is_owner  Whether the hand belongs to the player viewing the stream
 * @effect          Writes one player's hand line of a VIEW stream to `stdout`
 */
void print_view_hand_line(const struct PlayerState *player, char key,
                          bool is_owner) {
  printf("  %c:", key);
  if (is_owner) {
    for (int c = 0; c < player->hand_size; c++)
      printf(" %d", player->hand[c]);
  } else {
    int lo = player->known_lowest;
    int hi = player->known_highest;
    int sz = player->hand_size;
    for (int c = 0; c < lo; c++)
      printf(" %d", player->hand[c]);
    for (int c = 0; c < sz - lo - hi; c++)
      printf(" ?");
    for (int c = sz - hi; c < sz; c++)
      printf(" %d", player->hand[c]);
  }
  printf("\n");
}

/**
 * Prints a player view (.trio.view stream) of the game state
 *
 * @param game    The game state to print
 * @param viewer  The index of the viewing player (0=a, 1=b, 2=c)
 * @effect        Writes a full VIEW stream to `stdout`
 */
void print_view_stream(const struct GameState *game, int viewer) {
  print_players_section(game);
  printf("current: %c\n", 'a' + game->current);
  print_turn_section(game);
  print_trios_section(game);
  print_view_board_line(&game->board);
  printf("hands:\n");
  for (int p = 0; p < 3; p++)
    print_view_hand_line(&game->players[p], 'a' + p, p == viewer);
}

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

// Error reporting
// ---------------

/**
 * Reports a "too many arguments" error and exits
 *
 * @effect  Writes an error message to `stderr` and terminates the program with
 *          exit code 1
 */
void report_too_many_args(void) {
  fprintf(stderr, "error: too many arguments\n");
  exit(1);
}

/**
 * Reports a "missing player key" error and exits
 *
 * @effect  Writes an error message to `stderr` and terminates the program with
 *          exit code 1
 */
void report_missing_player_key(void) {
  fprintf(stderr, "error: missing player key\n");
  exit(1);
}

/**
 * Reports an "invalid player key" error and exits
 *
 * @param key  The invalid key string
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_invalid_player_key(const char *key) {
  fprintf(stderr, "error: invalid player key '%s'\n", key);
  exit(1);
}

/**
 * Reports an "unknown subcommand" error and exits
 *
 * @param cmd  The unknown subcommand
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_unknown_subcommand(const char *cmd) {
  fprintf(stderr, "error: unknown subcommand '%s'\n", cmd);
  exit(1);
}

/**
 * Reports a "missing field" error and exits
 *
 * @param type  The field type ("key" or "section")
 * @param name  The field name
 * @effect      Writes an error message to `stderr` and terminates the program
 *              with exit code 1
 */
void report_missing_field(const char *type, const char *name) {
  fprintf(stderr, "error: missing %s '%s'\n", type, name);
  exit(1);
}

/**
 * Reports a "duplicate field" error and exits
 *
 * @param type  The field type ("key" or "section")
 * @param name  The field name
 * @effect      Writes an error message to `stderr` and terminates the program
 *              with exit code 1
 */
void report_duplicate_field(const char *type, const char *name) {
  fprintf(stderr, "error: duplicate %s '%s'\n", type, name);
  exit(1);
}

/**
 * Reports a "wrong entry count" error and exits
 *
 * @param label  The section or field label (e.g. "players section")
 * @param unit   The unit name (e.g. "entries" or "values")
 * @param n      The expected count
 * @effect       Writes an error message to `stderr` and terminates the program
 *               with exit code 1
 */
void report_wrong_count(const char *label, const char *unit, int n) {
  fprintf(stderr, "error: %s must have exactly %d %s\n", label, n, unit);
  exit(1);
}

/**
 * Reports a "wrong section key" error and exits
 *
 * @param section   The section name (e.g. "players")
 * @param expected  The expected key character
 * @param got       The actual key character found
 * @effect          Writes an error message to `stderr` and terminates the
 *                  program with exit code 1
 */
void report_wrong_section_key(const char *section, char expected, char got) {
  fprintf(stderr, "error: expected key '%c' in %s section, got '%c'\n",
          expected, section, got);
  exit(1);
}

/**
 * Reports an "empty player name" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_empty_player_name(int p) {
  fprintf(stderr, "error: player '%c' has an empty name\n", 'a' + p);
  exit(1);
}

/**
 * Reports a "duplicate player name" error and exits
 *
 * @param name  The duplicate name
 * @effect      Writes an error message to `stderr` and terminates the program
 *              with exit code 1
 */
void report_duplicate_player_name(const char *name) {
  fprintf(stderr, "error: duplicate player name '%s'\n", name);
  exit(1);
}

/**
 * Reports an "invalid current player key" error and exits
 *
 * @param c  The invalid current player index
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_current_key(int c) {
  fprintf(stderr, "error: invalid current player key '%c'\n", 'a' + c);
  exit(1);
}

/**
 * Reports an "invalid board_state value" error and exits
 *
 * @param s  The invalid state character
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_board_state_value(char s) {
  fprintf(stderr, "error: invalid board_state value '%c'\n", s);
  exit(1);
}

/**
 * Reports an "invalid board value" error and exits
 *
 * @param v  The invalid card value
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_board_value(int v) {
  fprintf(stderr, "error: invalid board value %d\n", v);
  exit(1);
}

/**
 * Reports a "taken board position not in trios" error and exits
 *
 * @param pos  The 1-based board position
 * @param v    The card value at that position
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_taken_board_not_in_trios(int pos, int v) {
  fprintf(stderr,
          "error: taken board position %d (value %d) is not in any"
          " player's trios\n", pos, v);
  exit(1);
}

/**
 * Reports an "invalid hand value" error and exits
 *
 * @param v  The invalid card value
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_hand_value(int v) {
  fprintf(stderr, "error: invalid hand value %d\n", v);
  exit(1);
}

/**
 * Reports a "hand not sorted" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_hand_not_sorted(int p) {
  fprintf(stderr, "error: hand of player '%c' is not sorted\n", 'a' + p);
  exit(1);
}

/**
 * Reports an "invalid trios value" error and exits
 *
 * @param v  The invalid card value
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_trios_value(int v) {
  fprintf(stderr, "error: invalid trios value %d\n", v);
  exit(1);
}

/**
 * Reports a "trios not sorted" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_trios_not_sorted(int p) {
  fprintf(stderr, "error: trios of player '%c' are not sorted\n", 'a' + p);
  exit(1);
}

/**
 * Reports an "invalid known lowest value" error and exits
 *
 * @param v  The invalid value
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_known_lowest_value(int v) {
  fprintf(stderr, "error: invalid known lowest value %d\n", v);
  exit(1);
}

/**
 * Reports a "known_lowest exceeds hand size" error and exits
 *
 * @param p   The player index (0=a, 1=b, 2=c)
 * @param lo  The known_lowest value
 * @param sz  The hand size
 * @effect    Writes an error message to `stderr` and terminates the program
 *            with exit code 1
 */
void report_known_lowest_exceeds_hand(int p, int lo, int sz) {
  fprintf(stderr,
          "error: known_lowest of player '%c' (%d) exceeds hand size (%d)\n",
          'a' + p, lo, sz);
  exit(1);
}

/**
 * Reports an "invalid known highest value" error and exits
 *
 * @param v  The invalid value
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_known_highest_value(int v) {
  fprintf(stderr, "error: invalid known highest value %d\n", v);
  exit(1);
}

/**
 * Reports a "known_highest exceeds hand size" error and exits
 *
 * @param p   The player index (0=a, 1=b, 2=c)
 * @param hi  The known_highest value
 * @param sz  The hand size
 * @effect    Writes an error message to `stderr` and terminates the program
 *            with exit code 1
 */
void report_known_highest_exceeds_hand(int p, int hi, int sz) {
  fprintf(stderr,
          "error: known_highest of player '%c' (%d) exceeds hand size (%d)\n",
          'a' + p, hi, sz);
  exit(1);
}

/**
 * Reports a "missing lowest in known section" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_known_missing_lowest(int p) {
  fprintf(stderr, "error: missing 'lowest' for player '%c' in known section\n",
          'a' + p);
  exit(1);
}

/**
 * Reports a "duplicate lowest in known section" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_known_duplicate_lowest(int p) {
  fprintf(stderr,
          "error: duplicate 'lowest' for player '%c' in known section\n",
          'a' + p);
  exit(1);
}

/**
 * Reports a "missing highest in known section" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_known_missing_highest(int p) {
  fprintf(stderr,
          "error: missing 'highest' for player '%c' in known section\n",
          'a' + p);
  exit(1);
}

/**
 * Reports a "duplicate highest in known section" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_known_duplicate_highest(int p) {
  fprintf(stderr,
          "error: duplicate 'highest' for player '%c' in known section\n",
          'a' + p);
  exit(1);
}

/**
 * Reports an "invalid turn action" error and exits
 *
 * @param action  The invalid action string
 * @effect        Writes an error message to `stderr` and terminates the
 *                program with exit code 1
 */
void report_invalid_turn_action(const char *action) {
  fprintf(stderr, "error: invalid turn action '%s'\n", action);
  exit(1);
}

/**
 * Reports a "turn action values mismatch" error and exits
 *
 * @param v0  The value revealed by the first action
 * @param v1  The value revealed by the second action
 * @effect    Writes an error message to `stderr` and terminates the program
 *            with exit code 1
 */
void report_turn_values_mismatch(int v0, int v1) {
  fprintf(stderr,
          "error: turn actions reveal different values (%d and %d)\n",
          v0, v1);
  exit(1);
}

/**
 * Reports a "wrong card count" error and exits
 *
 * @param v      The card value
 * @param count  The actual count found
 * @effect       Writes an error message to `stderr` and terminates the program
 *               with exit code 1
 */
void report_wrong_card_count(int v, int count) {
  fprintf(stderr, "error: value %d appears %d times (expected 3)\n", v, count);
  exit(1);
}

/**
 * Reports a "missing direction" error and exits
 *
 * @effect  Writes an error message to `stderr` and terminates the program with
 *          exit code 1
 */
void report_missing_direction(void) {
  fprintf(stderr, "error: missing direction\n");
  exit(1);
}

/**
 * Reports an "invalid direction" error and exits
 *
 * @param dir  The invalid direction string
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_invalid_direction(const char *dir) {
  fprintf(stderr, "error: invalid direction '%s'\n", dir);
  exit(1);
}

/**
 * Reports a "missing board position" error and exits
 *
 * @effect  Writes an error message to `stderr` and terminates the program with
 *          exit code 1
 */
void report_missing_board_position(void) {
  fprintf(stderr, "error: missing board position\n");
  exit(1);
}

/**
 * Reports an "invalid board position" error and exits
 *
 * @param pos  The invalid position string
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_invalid_board_position(const char *pos) {
  fprintf(stderr, "error: invalid board position '%s'\n", pos);
  exit(1);
}

/**
 * Reports a "board position already taken" error and exits
 *
 * @param pos  The 1-based board position
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_board_position_already_taken(int pos) {
  fprintf(stderr, "error: board position %d is already taken\n", pos);
  exit(1);
}

/**
 * Reports a "player cannot ask themselves" error and exits
 *
 * @param player  The player key
 * @effect        Writes an error message to `stderr` and terminates the
 *                program with exit code 1
 */
void report_player_cannot_ask_self(char player) {
  fprintf(stderr, "error: player '%c' cannot ask themselves\n", player);
  exit(1);
}

// Validation
// ----------

/**
 * Validates that all board_state values are '?', 'K', or '_'
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_invalid_board_state_value`
 *              if an invalid value is found; otherwise none
 */
void validate_board_state_values(const struct GameState *game) {
  for (int c = 0; c < 9; c++) {
    char s = game->board.state[c];
    if (s != '?' && s != 'K' && s != '_')
      report_invalid_board_state_value(s);
  }
}

/**
 * Validates that all board card values are between 1 and 12
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_invalid_board_value` if an
 *              invalid value is found; otherwise none
 */
void validate_board_values(const struct GameState *game) {
  for (int c = 0; c < 9; c++) {
    int v = game->board.cards[c];
    if (game->board.state[c] != '_' && (v < 1 || v > 12))
      report_invalid_board_value(v);
  }
}

/**
 * Validates that each player's trios list is sorted in ascending order
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_trios_not_sorted` if a list
 *              is unsorted; otherwise none
 */
void validate_trios_sorted(const struct GameState *game) {
  for (int p = 0; p < 3; p++)
    for (int t = 1; t < game->players[p].num_trios; t++)
      if (game->players[p].trios[t] < game->players[p].trios[t - 1])
        report_trios_not_sorted(p);
}

/**
 * Validates that all trios values are between 1 and 12
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_invalid_trios_value` if an
 *              invalid value is found; otherwise none
 */
void validate_trios_values(const struct GameState *game) {
  for (int p = 0; p < 3; p++)
    for (int t = 0; t < game->players[p].num_trios; t++) {
      int v = game->players[p].trios[t];
      if (v < 1 || v > 12)
        report_invalid_trios_value(v);
    }
}

/**
 * Validates that all known lowest/highest values are between 0 and 2
 * and do not exceed the player's hand size
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via one of the known-value `report_*`
 *              functions if a value is invalid; otherwise none
 */
void validate_known_values(const struct GameState *game) {
  for (int p = 0; p < 3; p++) {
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
 * Validates that each player's hand is sorted in ascending order
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_hand_not_sorted` if a hand
 *              is unsorted; otherwise none
 */
void validate_hand_sorted(const struct GameState *game) {
  for (int p = 0; p < 3; p++)
    for (int c = 1; c < game->players[p].hand_size; c++)
      if (game->players[p].hand[c] < game->players[p].hand[c - 1])
        report_hand_not_sorted(p);
}

/**
 * Validates that all hand card values are between 1 and 12
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_invalid_hand_value` if an
 *              invalid value is found; otherwise none
 */
void validate_hand_values(const struct GameState *game) {
  for (int p = 0; p < 3; p++)
    for (int c = 0; c < game->players[p].hand_size; c++) {
      int v = game->players[p].hand[c];
      if (v < 1 || v > 12)
        report_invalid_hand_value(v);
    }
}

/**
 * Validates the value types of all fields
 *
 * @param game  The game state to validate
 * @effect      Terminates the program (see the `validate_*` functions it
 *              calls) if any value is invalid; otherwise none
 */
void validate_value_types(const struct GameState *game) {
  validate_board_state_values(game);
  validate_board_values(game);
  validate_trios_values(game);
  validate_trios_sorted(game);
  validate_hand_values(game);
  validate_hand_sorted(game);
  validate_known_values(game);
}

/**
 * Returns the card value revealed by a turn action
 *
 * @param game        The game state
 * @param actions     The array of turn actions
 * @param action_idx  The index of the action to evaluate
 * @return            The card value revealed by the action
 */
int get_action_value(const struct GameState *game,
                     const char actions[][MAX_LINE], int action_idx) {
  const char *action = actions[action_idx];
  if (strncmp(action, "board ", 6) == 0) {
    return game->board.cards[action[6] - '1'];
  }
  int p = action[0] - 'a';
  if (p < 0 || p > 2 || action[1] != ' ') return 0;
  bool is_lowest = strcmp(action + 2, "lowest") == 0;
  int count = 0;
  for (int i = 0; i < action_idx; i++) {
    if (actions[i][0] == action[0] &&
        strcmp(actions[i] + 2, action + 2) == 0)
      count++;
  }
  int sz = game->players[p].hand_size;
  if (is_lowest) {
    return count < sz ? game->players[p].hand[count] : 0;
  } else {
    return count < sz ? game->players[p].hand[sz - 1 - count] : 0;
  }
}

/**
 * Returns true if the turn action string is valid, false otherwise
 *
 * @param action  The action string to check
 */
bool is_valid_turn_action(const char *action) {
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

/**
 * Validates that 2 turn actions reveal cards of the same value
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_turn_values_mismatch` if the
 *              two actions reveal different values; otherwise none
 */
void validate_turn_values(const struct GameState *game) {
  if (game->turn.num_actions < 2) return;
  int v0 = get_action_value(game, game->turn.actions, 0);
  int v1 = get_action_value(game, game->turn.actions, 1);
  if (v0 != v1)
    report_turn_values_mismatch(v0, v1);
}

/**
 * Validates the format of each turn action
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_invalid_turn_action` if an
 *              action is invalid; otherwise none
 */
void validate_turn_actions(const struct GameState *game) {
  for (int a = 0; a < game->turn.num_actions; a++)
    if (!is_valid_turn_action(game->turn.actions[a]))
      report_invalid_turn_action(game->turn.actions[a]);
}

/**
 * Validates the structure of the known section
 *
 * @param parsing  The parsing state to validate
 * @effect         Terminates the program via one of the `report_known_*`
 *                 functions if the section is malformed; otherwise none
 */
void validate_known_structure(const struct ParsingState *parsing) {
  for (int p = 0; p < 3; p++) {
    if (parsing->known_lowest_count[p] == 0)
      report_known_missing_lowest(p);
    else if (parsing->known_lowest_count[p] > 1)
      report_known_duplicate_lowest(p);
    if (parsing->known_highest_count[p] == 0)
      report_known_missing_highest(p);
    else if (parsing->known_highest_count[p] > 1)
      report_known_duplicate_highest(p);
  }
}

/**
 * Validates that all mandatory fields are present and not duplicated
 *
 * @param parsing  The parsing state to validate
 * @effect         Terminates the program via `report_missing_field` or
 *                 `report_duplicate_field` if a field is missing or
 *                 duplicated; otherwise none
 */
void validate_fields(const struct ParsingState *parsing) {
  static const char *field_names[] = {
    "players", "current", "turn", "board_state",
    "known", "trios", "board", "hands"
  };
  static const char *field_types[] = {
    "section", "key", "section", "key",
    "section", "section", "key", "section"
  };
  for (int f = 0; f < FIELD_COUNT; f++) {
    if (parsing->seen_fields[f] == 0)
      report_missing_field(field_types[f], field_names[f]);
    else if (parsing->seen_fields[f] > 1)
      report_duplicate_field(field_types[f], field_names[f]);
  }
}

/**
 * Validates that all player names are unique
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_duplicate_player_name` if
 *              two players share a name; otherwise none
 */
void validate_unique_player_names(const struct GameState *game) {
  for (int p = 0; p < 3; p++)
    for (int q = p + 1; q < 3; q++)
      if (strcmp(game->players[p].name, game->players[q].name) == 0)
        report_duplicate_player_name(game->players[p].name);
}

/**
 * Validates that all player names are non-empty
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_empty_player_name` if a name
 *              is empty; otherwise none
 */
void validate_player_names(const struct GameState *game) {
  for (int p = 0; p < 3; p++)
    if (game->players[p].name[0] == '\0')
      report_empty_player_name(p);
}

/**
 * Validates that section entries use the correct player keys
 *
 * @param parsing  The parsing state to validate
 * @effect         Terminates the program via `report_wrong_section_key` if a
 *                 section uses the wrong keys; otherwise none
 */
void validate_section_keys(const struct ParsingState *parsing) {
  if (parsing->players_wrong_key)
    report_wrong_section_key("players", parsing->players_expected_key,
                             parsing->players_wrong_key);
  if (parsing->trios_wrong_key)
    report_wrong_section_key("trios", parsing->trios_expected_key,
                             parsing->trios_wrong_key);
  if (parsing->hands_wrong_key)
    report_wrong_section_key("hands", parsing->hands_expected_key,
                             parsing->hands_wrong_key);
}

/**
 * Validates that all sections have the correct number of entries
 *
 * @param parsing  The parsing state to validate
 * @effect         Terminates the program via `report_wrong_count` if an entry
 *                 count is wrong; otherwise none
 */
void validate_entry_counts(const struct ParsingState *parsing) {
  if (parsing->num_players_entries != 3)
    report_wrong_count("players section", "entries", 3);
  if (parsing->num_trios_entries != 3)
    report_wrong_count("trios section", "entries", 3);
  if (parsing->num_hands_entries != 3)
    report_wrong_count("hands section", "entries", 3);
  if (parsing->num_board_values != 9)
    report_wrong_count("board", "values", 9);
  if (parsing->num_board_state_values != 9)
    report_wrong_count("board_state", "values", 9);
}

/**
 * Validates that the current player key is valid
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_invalid_current_key` if the
 *              key is invalid; otherwise none
 */
void validate_current(const struct GameState *game) {
  if (game->current < 0 || game->current > 2)
    report_invalid_current_key(game->current);
}

/**
 * Validates that each card value 1-12 appears exactly 3 times across
 * hands, active board positions, and completed trios
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_wrong_card_count` if a
 *              card's count is wrong; otherwise none
 */
void validate_card_counts(const struct GameState *game) {
  for (int v = 1; v <= 12; v++) {
    int count = 0;
    for (int p = 0; p < 3; p++)
      for (int c = 0; c < game->players[p].hand_size; c++)
        if (game->players[p].hand[c] == v) count++;
    for (int c = 0; c < 9; c++)
      if (game->board.state[c] != '_' && game->board.cards[c] == v)
        count++;
    for (int p = 0; p < 3; p++)
      for (int t = 0; t < game->players[p].num_trios; t++)
        if (game->players[p].trios[t] == v) count += 3;
    if (count != 3)
      report_wrong_card_count(v, count);
  }
}

/**
 * Validates that each taken board position matches a collected trio value
 *
 * @param game  The game state to validate
 * @effect      Terminates the program via `report_taken_board_not_in_trios` if
 *              a collected value isn't in any trios; otherwise none
 */
void validate_taken_board_positions(const struct GameState *game) {
  for (int c = 0; c < 9; c++) {
    if (game->board.state[c] != '_') continue;
    int v = game->board.cards[c];
    bool found = false;
    for (int p = 0; p < 3 && !found; p++)
      for (int t = 0; t < game->players[p].num_trios && !found; t++)
        if (game->players[p].trios[t] == v) found = true;
    if (!found)
      report_taken_board_not_in_trios(c + 1, v);
  }
}

/**
 * Validates the app state and prints errors on stderr
 *
 * @param app  The app state to validate
 * @effect     Terminates the program (see the `validate_*` functions it calls)
 *             if the game state is invalid; otherwise none
 */
void validate_game_state(const struct AppState *app) {
  validate_fields(&app->parsing);
  validate_entry_counts(&app->parsing);
  validate_player_names(&app->game);
  validate_unique_player_names(&app->game);
  validate_section_keys(&app->parsing);
  validate_known_structure(&app->parsing);
  validate_value_types(&app->game);
  validate_turn_actions(&app->game);
  validate_turn_values(&app->game);
  validate_current(&app->game);
  validate_taken_board_positions(&app->game);
  validate_card_counts(&app->game);
}

// Subcommands
// -----------

/**
 * Reads and validates a TRIO stream from stdin into the app state
 *
 * @param app  The app state to populate
 * @effect     Reads a stream from `stdin`; terminates the program if it is
 *             invalid (see `validate_game_state`)
 */
void read_trio_stream(struct AppState *app) {
  read_game_state(app);
  validate_game_state(app);
}

/**
 * Inserts a trio value into a player's trios list in sorted order
 *
 * @param game   The game state to update
 * @param p      The player index (0=a, 1=b, 2=c)
 * @param value  The trio value to insert
 */
void insert_trio(struct GameState *game, int p, int value) {
  int n = game->players[p].num_trios;
  int i = n;
  while (i > 0 && game->players[p].trios[i - 1] > value) {
    game->players[p].trios[i] = game->players[p].trios[i - 1];
    --i;
  }
  game->players[p].trios[i] = value;
  ++game->players[p].num_trios;
}

/**
 * Returns true if two turn actions target the same player and direction
 * (e.g., both "b lowest"), false otherwise
 *
 * @param a  The first turn action
 * @param b  The second turn action
 * @return   true if both actions target the same player and direction
 */
bool same_player_action(const char *a, const char *b) {
  return a[0] == b[0] && strcmp(a + 2, b + 2) == 0;
}

/**
 * Returns the known-card count remaining after collecting `count` cards from
 * that end of the hand: cards that were counted as known are now gone, but
 * any further known cards shift into view and stay known, so the count never
 * drops below 0
 *
 * @param known  The known-card count before collection
 * @param count  The number of cards collected from that end of the hand
 * @return       The known-card count after collection
 */
int collected_known_count(int known, int count) {
  return known > count ? known - count : 0;
}

/**
 * Resolves the three matching turn actions that just formed a trio: clears
 * the board position of each "board N" action, and removes the revealed
 * cards of each "<player> <direction>" action from that player's hand
 * (decreasing the corresponding known counter by as many cards as were
 * collected from that end, since the remaining known cards stay known)
 *
 * @param game     The game state to update
 * @param actions  The three matching turn actions
 */
void collect_trio_actions(struct GameState *game,
                          const char actions[3][MAX_LINE]) {
  for (int i = 0; i < 3; i++) {
    const char *action = actions[i];
    if (strncmp(action, "board ", 6) == 0) {
      game->board.state[action[6] - '1'] = '_';
      continue;
    }
    bool first = true;
    for (int j = 0; j < i; j++)
      if (same_player_action(actions[j], action))
        first = false;
    if (!first) continue;
    int count = 0;
    for (int j = 0; j < 3; j++)
      if (same_player_action(actions[j], action))
        ++count;
    int p = action[0] - 'a';
    bool is_lowest = strcmp(action + 2, "lowest") == 0;
    game->players[p].hand_size -= count;
    if (is_lowest) {
      for (int c = 0; c < game->players[p].hand_size; c++)
        game->players[p].hand[c] = game->players[p].hand[c + count];
      game->players[p].known_lowest =
          collected_known_count(game->players[p].known_lowest, count);
    } else {
      game->players[p].known_highest =
          collected_known_count(game->players[p].known_highest, count);
    }
  }
}

/**
 * Ends the current turn: clears the recorded actions and advances to the
 * next player
 *
 * @param game  The game state to update
 */
void end_turn(struct GameState *game) {
  game->turn.num_actions = 0;
  game->current = (game->current + 1) % 3;
}

/**
 * Records the first or second action of the turn. If it is the second
 * action, compares its revealed value to the first one's and ends the turn
 * early on a mismatch
 *
 * @param game        The game state to update
 * @param action_str  The string representation of the action to record
 */
void record_turn_action(struct GameState *game, const char *action_str) {
  snprintf(game->turn.actions[game->turn.num_actions], MAX_LINE,
           "%s", action_str);
  ++game->turn.num_actions;
  if (game->turn.num_actions == 2) {
    int v0 = get_action_value(game, (const char (*)[MAX_LINE]) game->turn.actions, 0);
    int v1 = get_action_value(game, (const char (*)[MAX_LINE]) game->turn.actions, 1);
    if (v0 != v1)
      end_turn(game);
  }
}

/**
 * Resolves the third and final action of the turn: if its revealed value
 * matches the first action's, the three actions form a trio, which gets
 * collected; the turn ends either way
 *
 * @param game        The game state to update
 * @param action_str  The string representation of the action to resolve
 * @return            true if a trio was formed, false otherwise
 */
bool resolve_turn_action(struct GameState *game, const char *action_str) {
  char actions[3][MAX_LINE];
  memcpy(actions, game->turn.actions, sizeof(game->turn.actions));
  snprintf(actions[2], MAX_LINE, "%s", action_str);
  const char (*const_actions)[MAX_LINE] = (const char (*)[MAX_LINE]) actions;
  int v0 = get_action_value(game, const_actions, 0);
  int v2 = get_action_value(game, const_actions, 2);
  bool forms_trio = v2 == v0;
  if (forms_trio) {
    collect_trio_actions(game, const_actions);
    insert_trio(game, game->current, v0);
  }
  end_turn(game);
  return forms_trio;
}

/**
 * Reveals a player's lowest or highest card as a turn action: records or
 * resolves the action and updates the revealed player's known card count
 *
 * @param game       The game state to update
 * @param player     The player key whose card is revealed (a, b, or c)
 * @param direction  The direction to reveal ("lowest" or "highest")
 */
void reveal_player_card(struct GameState *game, char player,
                        const char *direction) {
  int p = player - 'a';
  bool is_lowest = strcmp(direction, "lowest") == 0;
  char action_str[MAX_LINE];
  snprintf(action_str, MAX_LINE, "%c %s", player, direction);
  bool bumps_known_count;
  if (game->turn.num_actions < 2) {
    record_turn_action(game, action_str);
    bumps_known_count = true;
  } else {
    bumps_known_count = !resolve_turn_action(game, action_str);
  }
  if (bumps_known_count) {
    if (is_lowest)
      ++game->players[p].known_lowest;
    else
      ++game->players[p].known_highest;
  }
}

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
  struct AppState app;
  read_trio_stream(&app);
  struct GameState *game = &app.game;
  if (player - 'a' == game->current)
    report_player_cannot_ask_self(player);
  reveal_player_card(game, player, direction);
  print_trio_stream(game);
}

/**
 * Runs the show subcommand
 *
 * @param direction  The direction to reveal ("lowest" or "highest")
 * @effect           Reads a TRIO stream from `stdin` and writes the result to
 *                   `stdout`
 */
void run_show(const char *direction) {
  struct AppState app;
  read_trio_stream(&app);
  struct GameState *game = &app.game;
  reveal_player_card(game, 'a' + game->current, direction);
  print_trio_stream(game);
}

/**
 * Runs the flip subcommand
 *
 * @param pos  The 1-based board position to flip
 * @effect     Reads a TRIO stream from `stdin` and writes the result to
 *             `stdout`; terminates the program if the position is taken
 */
void run_flip(int pos) {
  struct AppState app;
  read_trio_stream(&app);
  struct GameState *game = &app.game;
  if (game->board.state[pos - 1] == '_')
    report_board_position_already_taken(pos);
  if (game->board.state[pos - 1] == '?')
    game->board.state[pos - 1] = 'K';
  char action_str[MAX_LINE];
  snprintf(action_str, MAX_LINE, "board %d", pos);
  if (game->turn.num_actions < 2)
    record_turn_action(game, action_str);
  else
    resolve_turn_action(game, action_str);
  print_trio_stream(game);
}

/**
 * Runs the init subcommand
 *
 * @effect  Reads an INIT stream from `stdin` and writes the resulting TRIO
 *          stream to `stdout`
 */
void run_init(void) {
  struct AppState app;
  read_game_state(&app);
  print_trio_stream(&app.game);
}

/**
 * Runs the validate subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes `valid` to `stdout`
 * @return  0 if valid, 1 otherwise
 */
int run_validate(void) {
  struct AppState app;
  read_trio_stream(&app);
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
  struct AppState app;
  read_trio_stream(&app);
  for (int p = 0; p < 3; p++)
    print_known(&app.game.players[p]);
}

/**
 * Runs the hand subcommand
 *
 * @param key  The player key
 * @effect     Reads a TRIO stream from `stdin` and writes the player's hand to
 *             `stdout`
 */
void run_hand(char key) {
  struct AppState app;
  read_trio_stream(&app);
  print_hand(&app.game.players[key - 'a']);
}

/**
 * Runs the view subcommand
 *
 * @param key  The player key
 * @effect     Reads a TRIO stream from `stdin` and writes the corresponding
 *             VIEW stream to `stdout`
 */
void run_view(char key) {
  struct AppState app;
  read_trio_stream(&app);
  print_view_stream(&app.game, key - 'a');
}

/**
 * Runs the winner subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the winner's name to
 *          `stdout`
 */
void run_winner(void) {
  struct AppState app;
  read_trio_stream(&app);
  print_winner(&app.game);
}

/**
 * Runs the score subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes each player's score to
 *          `stdout`
 */
void run_score(void) {
  struct AppState app;
  read_trio_stream(&app);
  for (int p = 0; p < 3; p++)
    print_score(&app.game.players[p]);
}

/**
 * Runs the board subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the board to `stdout`
 */
void run_board(void) {
  struct AppState app;
  read_trio_stream(&app);
  print_board(&app.game.board);
}

/**
 * Runs the players subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes each player's name to
 *          `stdout`
 */
void run_players(void) {
  struct AppState app;
  read_trio_stream(&app);
  for (int p = 0; p < 3; p++)
    print_player(&app.game.players[p]);
}

/**
 * Runs the current subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the current player's
 *          name to `stdout`
 */
void run_current(void) {
  struct AppState app;
  read_trio_stream(&app);
  print_player(&app.game.players[app.game.current]);
}

/**
 * Runs the turn subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the current turn's
 *          actions to `stdout`
 */
void run_turn(void) {
  struct AppState app;
  read_trio_stream(&app);
  print_turn(&app.game);
}

/**
 * Runs the trios subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes each player's collected
 *          trios to `stdout`
 */
void run_trios(void) {
  struct AppState app;
  read_trio_stream(&app);
  for (int p = 0; p < 3; p++)
    print_trio(&app.game.players[p]);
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

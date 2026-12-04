#include "stream.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "board.h"
#include "game.h"
#include "player.h"
#include "report.h"
#include "turn.h"

// Constants
// ---------

// The initial capacity of the buffer in which a line is read on `stdin`
// (lines may be longer: the buffer is then enlarged as needed)
#define INITIAL_LINE_CAPACITY 50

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

// The parsing state (tracks structural properties during parsing)
struct ParsingState {
  // How many times each mandatory field was seen during parsing
  int seen_fields[FIELD_COUNT];
  // The number of entries parsed in the players section
  int num_players_entries;
  // The number of entries parsed in the trios section
  int num_trios_entries;
  // The number of entries parsed in the hands section
  int num_hands_entries;
  // The number of values parsed on the board line
  int num_board_values;
  // The number of values parsed on the board_state line
  int num_board_state_values;
  // The expected key at the position of the first wrong key in players section
  char players_expected_key;
  // The first wrong key found in the players section (0 if none)
  char players_wrong_key;
  // The expected key at the position of the first wrong key in trios section
  char trios_expected_key;
  // The first wrong key found in the trios section (0 if none)
  char trios_wrong_key;
  // The expected key at the position of the first wrong key in hands section
  char hands_expected_key;
  // The first wrong key found in the hands section (0 if none)
  char hands_wrong_key;
  // The number of times 'lowest' appears per player in the known section
  int known_lowest_count[NUM_PLAYERS];
  // The number of times 'highest' appears per player in the known section
  int known_highest_count[NUM_PLAYERS];
};

// A stream reader (game being read + parsing state)
struct StreamReader {
  // The game being read
  struct Game *game;
  // The parsing state
  struct ParsingState parsing;
};

// Parsing
// -------

/**
 * Initializes the parsing state to default values
 *
 * @param parsing  The parsing state to initialize
 */
static void stream_init_parsing_state(struct ParsingState *parsing) {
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
  for (int p = 0; p < NUM_PLAYERS; p++) {
    parsing->known_lowest_count[p] = 0;
    parsing->known_highest_count[p] = 0;
  }
}

/**
 * Parses a player line and stores the player's name in the game
 *
 * @param game  The game to update
 * @param line  The line to parse
 * @param n     The index of the player
 * @effect      Terminates the program via `report_out_of_memory` if the name
 *              cannot be allocated; otherwise none
 */
static void stream_parse_player_line(struct Game *game, const char *line,
                                     int n) {
  const char *name = line + 5;
  int len = strlen(name);
  if (len > 0 && name[len - 1] == '\n') --len;
  if (!player_set_name(&game->players[n], name, len))
    report_out_of_memory();
}

/**
 * Parses a current line and stores the current player index in the game
 *
 * @param game  The game to update
 * @param line  The line to parse
 */
static void stream_parse_current_line(struct Game *game, const char *line) {
  game_set_current(game, line[9] - 'a');
}

/**
 * Parses a turn action line and stores it in the game
 *
 * @param game  The game to update
 * @param line  The line to parse
 */
static void stream_parse_turn_line(struct Game *game, char *line) {
  if (game->turn.num_actions >= 2) return;
  char *action = line + 4;
  int len = strlen(action);
  if (len > 0 && action[len - 1] == '\n') action[len - 1] = '\0';
  turn_add_action(&game->turn, action);
}

/**
 * Parses a trios line and stores the trio values in the game
 *
 * @param game  The game to update
 * @param line  The line to parse
 * @param n     The index of the player
 */
static void stream_parse_trios_line(struct Game *game, const char *line,
                                    int n) {
  int trios[MAX_TRIOS];
  int num_trios = 0;
  const char *p = line + 5;
  int value;
  while (sscanf(p, "%d", &value) == 1 && num_trios < MAX_TRIOS) {
    trios[num_trios++] = value;
    while (*p == ' ') p++;
    while (*p >= '0' && *p <= '9') p++;
  }
  player_set_trios(&game->players[n], trios, num_trios);
}

/**
 * Returns true if a non-whitespace token remains in the text
 *
 * @param p  The remaining text to check
 * @return   true if a non-whitespace, non-newline character remains, false
 *           otherwise
 */
static bool stream_has_extra_token(const char *p) {
  p += strspn(p, " ");
  return *p != '\n' && *p != '\0';
}

/**
 * Parses the board line and stores the card values in the game
 *
 * @param reader  The stream reader to update
 * @param line    The line to parse
 */
static void stream_parse_board_line(struct StreamReader *reader,
                                    const char *line) {
  const char *p = line + 7;
  int value, consumed;
  reader->parsing.num_board_values = 0;
  for (int pos = 1; pos <= BOARD_SIZE; pos++) {
    if (sscanf(p, " %d%n", &value, &consumed) != 1) break;
    board_set_card(&reader->game->board, pos, value);
    p += consumed;
    reader->parsing.num_board_values++;
  }
  if (stream_has_extra_token(p)) reader->parsing.num_board_values++;
}

/**
 * Parses the board_state line and stores the states in the game
 *
 * @param reader  The stream reader to update
 * @param line    The line to parse
 */
static void stream_parse_board_state_line(struct StreamReader *reader,
                                          const char *line) {
  const char *p = line + 13;
  reader->parsing.num_board_state_values = 0;
  for (int pos = 1; pos <= BOARD_SIZE; pos++) {
    p += strspn(p, " ");
    if (*p == '\n' || *p == '\0') break;
    board_set_state(&reader->game->board, pos, *p);
    p++;
    reader->parsing.num_board_state_values++;
  }
  if (stream_has_extra_token(p)) reader->parsing.num_board_state_values++;
}

/**
 * Parses a hand line and stores the card values in the game
 *
 * @param game  The game to update
 * @param line  The line to parse
 * @param n     The index of the player
 */
static void stream_parse_hand_line(struct Game *game, const char *line, int n) {
  int hand[MAX_HAND_SIZE];
  int hand_size = 0;
  const char *p = line + 5;
  int value, consumed;
  while (hand_size < MAX_HAND_SIZE &&
         sscanf(p, " %d%n", &value, &consumed) == 1) {
    hand[hand_size++] = value;
    p += consumed;
  }
  player_set_hand(&game->players[n], hand, hand_size);
}

/**
 * Parses a known section line and stores the known counts in the game
 *
 * @param reader  The stream reader to update
 * @param line    The line to parse
 * @param n       The index of the current player (updated when a player
 *                key is read)
 */
static void stream_parse_known_line(struct StreamReader *reader,
                                    const char *line, int *n) {
  if (line[2] >= 'a' && line[2] <= 'c' && line[3] == ':') {
    *n = line[2] - 'a';
  } else if (strncmp(line + 4, "lowest: ", 8) == 0) {
    player_set_known(&reader->game->players[*n], true, line[12] - '0');
    reader->parsing.known_lowest_count[*n]++;
  } else if (strncmp(line + 4, "highest: ", 9) == 0) {
    player_set_known(&reader->game->players[*n], false, line[13] - '0');
    reader->parsing.known_highest_count[*n]++;
  }
}

/**
 * Detects the section header in a line
 *
 * @param line  The line to check
 * @return      The section, or SECTION_NONE if not a header
 */
static enum Section stream_detect_section(const char *line) {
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
 * @param reader        The stream reader to update
 * @param line          The line to parse
 * @param n             The player index counter
 * @param num_entries   The entry count to increment
 * @param expected_key  The expected key field to update on mismatch
 * @param wrong_key     The wrong key field to update on mismatch
 * @param parse_fn      The parse function to call
 */
static void stream_parse_player_section_entry(
    struct StreamReader *reader, char *line, int *n, int *num_entries,
    char *expected_key, char *wrong_key,
    void (*parse_fn)(struct Game *, const char *, int)) {
  (*num_entries)++;
  if (*n < NUM_PLAYERS) {
    if (line[2] != 'a' + *n && !*wrong_key) {
      *expected_key = 'a' + *n;
      *wrong_key = line[2];
    }
    parse_fn(reader->game, line, (*n)++);
  }
}

/**
 * Parses an indented line within a section
 *
 * @param reader   The stream reader to update
 * @param section  The current section
 * @param line     The line to parse
 * @param n        The player index counter
 */
static void stream_parse_section_line(struct StreamReader *reader,
                        enum Section section, char *line, int *n) {
  switch (section) {
    case SECTION_PLAYERS:
      stream_parse_player_section_entry(reader, line, n,
          &reader->parsing.num_players_entries,
          &reader->parsing.players_expected_key,
          &reader->parsing.players_wrong_key,
          stream_parse_player_line);
      break;
    case SECTION_TRIOS:
      stream_parse_player_section_entry(reader, line, n,
          &reader->parsing.num_trios_entries,
          &reader->parsing.trios_expected_key,
          &reader->parsing.trios_wrong_key,
          stream_parse_trios_line);
      break;
    case SECTION_TURN:
      stream_parse_turn_line(reader->game, line);
      break;
    case SECTION_HANDS:
      stream_parse_player_section_entry(reader, line, n,
          &reader->parsing.num_hands_entries,
          &reader->parsing.hands_expected_key,
          &reader->parsing.hands_wrong_key,
          stream_parse_hand_line);
      break;
    case SECTION_KNOWN:
      stream_parse_known_line(reader, line, n);
      break;
    default:
      break;
  }
}

/**
 * Processes a single line read from `stdin`
 *
 * @param reader   The stream reader to update
 * @param section  The current section (updated when a header is detected)
 * @param line     The line to process
 * @param n        The player index counter
 */
static void stream_process_line(struct StreamReader *reader,
                                enum Section *section, char *line, int *n) {
  if (line[0] == ' ') {
    stream_parse_section_line(reader, *section, line, n);
  } else if (strncmp(line, "current: ", 9) == 0) {
    stream_parse_current_line(reader->game, line);
    reader->parsing.seen_fields[FIELD_CURRENT]++;
  } else if (strncmp(line, "board_state: ", 13) == 0) {
    stream_parse_board_state_line(reader, line);
    reader->parsing.seen_fields[FIELD_BOARD_STATE]++;
  } else if (strncmp(line, "board: ", 7) == 0) {
    stream_parse_board_line(reader, line);
    reader->parsing.seen_fields[FIELD_BOARD]++;
  } else {
    *section = stream_detect_section(line);
    switch (*section) {
      case SECTION_PLAYERS:
        reader->parsing.seen_fields[FIELD_PLAYERS]++; break;
      case SECTION_TURN:
        reader->parsing.seen_fields[FIELD_TURN]++;    break;
      case SECTION_KNOWN:
        reader->parsing.seen_fields[FIELD_KNOWN]++;   break;
      case SECTION_TRIOS:
        reader->parsing.seen_fields[FIELD_TRIOS]++;   break;
      case SECTION_HANDS:
        reader->parsing.seen_fields[FIELD_HANDS]++;   break;
      default: break;
    }
    *n = 0;
  }
}

/**
 * Reads a line of arbitrary length from `stdin`, including its terminating
 * newline character, if any, into a dynamically allocated buffer
 *
 * The buffer is enlarged as needed, by doubling its capacity, so that it can
 * hold the whole line.
 *
 * @param line      The buffer (NULL if not allocated yet), possibly
 *                  reallocated
 * @param capacity  The capacity of the buffer, updated when it is enlarged
 * @return          true if a line was read, false if the end of the stream
 *                  was reached
 * @effect          Reads characters from `stdin`; terminates the program via
 *                  `report_out_of_memory` if the buffer cannot be enlarged
 */
static bool stream_read_line(char **line, size_t *capacity) {
  size_t length = 0;
  int c;
  while ((c = getchar()) != EOF) {
    if (length + 2 > *capacity) {
      size_t new_capacity =
          *capacity == 0 ? INITIAL_LINE_CAPACITY : 2 * *capacity;
      char *new_line = realloc(*line, new_capacity);
      if (new_line == NULL) report_out_of_memory();
      *line = new_line;
      *capacity = new_capacity;
    }
    (*line)[length++] = c;
    if (c == '\n') break;
  }
  if (length == 0) return false;
  (*line)[length] = '\0';
  return true;
}

/**
 * Reads a stream from `stdin`
 *
 * @param reader  The stream reader to populate
 * @effect        Reads a stream from `stdin`; terminates the program via
 *                `report_out_of_memory` if memory cannot be allocated
 */
static void stream_read(struct StreamReader *reader) {
  char *line = NULL;
  size_t capacity = 0;
  enum Section section = SECTION_NONE;
  int n = 0;
  game_init(reader->game);
  stream_init_parsing_state(&reader->parsing);
  while (stream_read_line(&line, &capacity))
    stream_process_line(reader, &section, line, &n);
  free(line);
}

// Structure validation
// --------------------

/**
 * Validates the structure of the known section
 *
 * @param parsing  The parsing state to validate
 * @effect         Terminates the program via one of the `report_known_*`
 *                 functions if the section is malformed; otherwise none
 */
static void stream_validate_known_structure(
    const struct ParsingState *parsing) {
  for (int p = 0; p < NUM_PLAYERS; p++) {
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
static void stream_validate_fields(const struct ParsingState *parsing) {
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
 * Validates that section entries use the correct player keys
 *
 * @param parsing  The parsing state to validate
 * @effect         Terminates the program via `report_wrong_section_key` if a
 *                 section uses the wrong keys; otherwise none
 */
static void stream_validate_section_keys(const struct ParsingState *parsing) {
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
static void stream_validate_entry_counts(const struct ParsingState *parsing) {
  if (parsing->num_players_entries != NUM_PLAYERS)
    report_wrong_count("players section", "entries", NUM_PLAYERS);
  if (parsing->num_trios_entries != NUM_PLAYERS)
    report_wrong_count("trios section", "entries", NUM_PLAYERS);
  if (parsing->num_hands_entries != NUM_PLAYERS)
    report_wrong_count("hands section", "entries", NUM_PLAYERS);
  if (parsing->num_board_values != BOARD_SIZE)
    report_wrong_count("board", "values", BOARD_SIZE);
  if (parsing->num_board_state_values != BOARD_SIZE)
    report_wrong_count("board_state", "values", BOARD_SIZE);
}

/**
 * Validates the structure of a TRIO stream, then the consistency of
 * the game it describes
 *
 * @param reader  The stream reader to validate
 * @effect        Terminates the program (see the `stream_validate_*`
 *                functions and `game_validate`) if the stream is invalid;
 *                otherwise none
 */
static void stream_validate(const struct StreamReader *reader) {
  stream_validate_fields(&reader->parsing);
  stream_validate_entry_counts(&reader->parsing);
  stream_validate_section_keys(&reader->parsing);
  stream_validate_known_structure(&reader->parsing);
  game_validate(reader->game);
}

// Reading
// -------

void stream_read_init(struct Game *game) {
  struct StreamReader reader;
  reader.game = game;
  stream_read(&reader);
}

void stream_read_trio(struct Game *game) {
  struct StreamReader reader;
  reader.game = game;
  stream_read(&reader);
  stream_validate(&reader);
}

// Writing
// -------

/**
 * Prints the `players:` section, listing each player's key and name
 *
 * @param game  The game to print from
 * @effect      Writes the `players:` section to `stdout`
 */
static void stream_print_players_section(const struct Game *game) {
  printf("players:\n");
  for (int p = 0; p < NUM_PLAYERS; p++)
    printf("  %c: %s\n", 'a' + p, game->players[p].name);
}

/**
 * Prints the `turn:` section, listing the actions taken so far this turn
 *
 * @param game  The game to print from
 * @effect      Writes the `turn:` section to `stdout`
 */
static void stream_print_turn_section(const struct Game *game) {
  printf("turn:\n");
  for (int a = 0; a < game->turn.num_actions; a++)
    printf("  - %s\n", game->turn.actions[a]);
}

/**
 * Prints the `known:` section, listing each player's known lowest and
 * highest counts
 *
 * @param game  The game to print from
 * @effect      Writes the `known:` section to `stdout`
 */
static void stream_print_known_section(const struct Game *game) {
  printf("known:\n");
  for (int p = 0; p < NUM_PLAYERS; p++) {
    printf("  %c:\n", 'a' + p);
    printf("    lowest: %d\n", game->players[p].known_lowest);
    printf("    highest: %d\n", game->players[p].known_highest);
  }
}

/**
 * Prints the `trios:` section, listing each player's collected trio values
 *
 * @param game  The game to print from
 * @effect      Writes the `trios:` section to `stdout`
 */
static void stream_print_trios_section(const struct Game *game) {
  printf("trios:\n");
  for (int p = 0; p < NUM_PLAYERS; p++) {
    printf("  %c:", 'a' + p);
    for (int t = 0; t < game->players[p].num_trios; t++)
      printf(" %d", game->players[p].trios[t]);
    printf("\n");
  }
}

/**
 * Prints the `board:` line, listing the value of every card on the board
 *
 * @param board  The board to print from
 * @effect       Writes the `board:` line to `stdout`
 */
static void stream_print_board_line(const struct Board *board) {
  printf("board:");
  for (int c = 0; c < BOARD_SIZE; c++)
    printf(" %d", board->cards[c]);
  printf("\n");
}

/**
 * Prints the `hands:` section, listing the full hand of each player
 *
 * @param game  The game to print from
 * @effect      Writes the `hands:` section to `stdout`
 */
static void stream_print_hands_section(const struct Game *game) {
  printf("hands:\n");
  for (int p = 0; p < NUM_PLAYERS; p++) {
    printf("  %c:", 'a' + p);
    for (int c = 0; c < game->players[p].hand_size; c++)
      printf(" %d", game->players[p].hand[c]);
    printf("\n");
  }
}

void stream_print_trio(const struct Game *game) {
  stream_print_players_section(game);
  printf("current: %c\n", 'a' + game->current);
  stream_print_turn_section(game);
  printf("board_state:");
  for (int c = 0; c < BOARD_SIZE; c++)
    printf(" %c", game->board.state[c]);
  printf("\n");
  stream_print_known_section(game);
  stream_print_trios_section(game);
  stream_print_board_line(&game->board);
  stream_print_hands_section(game);
}

/**
 * Prints the `board:` line of a VIEW stream: known cards show their value,
 * while hidden or taken positions show their state (`?` or `_`)
 *
 * @param board  The board to print from
 * @effect       Writes the `board:` line of a VIEW stream to `stdout`
 */
static void stream_print_view_board_line(const struct Board *board) {
  printf("board:");
  for (int c = 0; c < BOARD_SIZE; c++) {
    if (board->state[c] == BOARD_KNOWN)
      printf(" %d", board->cards[c]);
    else
      printf(" %c", board->state[c]);
  }
  printf("\n");
}

/**
 * Prints a single player's hand line of a VIEW stream: the full hand if
 * printed for its own owner, or only the publicly known lowest/highest cards
 * (with `?` for the hidden cards in between) otherwise
 *
 * @param player    The player to print from
 * @param key       The player's key (a, b or c)
 * @param is_owner  Whether the hand belongs to the player viewing the stream
 * @effect          Writes one player's hand line of a VIEW stream to `stdout`
 */
static void stream_print_view_hand_line(const struct Player *player, char key,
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

void stream_print_view(const struct Game *game, int viewer) {
  stream_print_players_section(game);
  printf("current: %c\n", 'a' + game->current);
  stream_print_turn_section(game);
  stream_print_trios_section(game);
  stream_print_view_board_line(&game->board);
  printf("hands:\n");
  for (int p = 0; p < NUM_PLAYERS; p++)
    stream_print_view_hand_line(&game->players[p], 'a' + p, p == viewer);
}

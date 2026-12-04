// Report
//
// Each function of this module writes a single error message, starting with
// `error: `, to `stderr` and terminates the program with exit code 1, except
// for `report_out_of_memory`, which uses exit code 2.

#ifndef REPORT_H
#define REPORT_H

/**
 * Reports a "too many arguments" error and exits
 *
 * @effect  Writes an error message to `stderr` and terminates the program with
 *          exit code 1
 */
void report_too_many_args(void);

/**
 * Reports a "missing player key" error and exits
 *
 * @effect  Writes an error message to `stderr` and terminates the program with
 *          exit code 1
 */
void report_missing_player_key(void);

/**
 * Reports an "invalid player key" error and exits
 *
 * @param key  The invalid key string
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_invalid_player_key(const char *key);

/**
 * Reports an "unknown subcommand" error and exits
 *
 * @param cmd  The unknown subcommand
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_unknown_subcommand(const char *cmd);

/**
 * Reports a "missing value for option" error and exits
 *
 * @param option  The name of the option, without dashes (e.g. `type`)
 * @effect        Writes an error message to `stderr` and terminates the
 *                program with exit code 1
 */
void report_missing_option_value(const char *option);

/**
 * Reports an "invalid action type" error and exits
 *
 * @param type    The invalid action type (not necessarily null-terminated)
 * @param length  The number of characters of the invalid action type
 * @effect        Writes an error message to `stderr` and terminates the
 *                program with exit code 1
 */
void report_invalid_action_type(const char *type, int length);

/**
 * Reports an "unknown option" error and exits
 *
 * @param option  The unknown option, as provided (including its dashes)
 * @effect        Writes an error message to `stderr` and terminates the
 *                program with exit code 1
 */
void report_unknown_option(const char *option);

/**
 * Reports a "missing field" error and exits
 *
 * @param type  The field type (`key` or `section`)
 * @param name  The field name
 * @effect      Writes an error message to `stderr` and terminates the program
 *              with exit code 1
 */
void report_missing_field(const char *type, const char *name);

/**
 * Reports a "duplicate field" error and exits
 *
 * @param type  The field type (`key` or `section`)
 * @param name  The field name
 * @effect      Writes an error message to `stderr` and terminates the program
 *              with exit code 1
 */
void report_duplicate_field(const char *type, const char *name);

/**
 * Reports a "wrong entry count" error and exits
 *
 * @param label  The section or field label (e.g. `players section`)
 * @param unit   The unit name (e.g. `entries` or `values`)
 * @param n      The expected count
 * @effect       Writes an error message to `stderr` and terminates the program
 *               with exit code 1
 */
void report_wrong_count(const char *label, const char *unit, int n);

/**
 * Reports a "wrong section key" error and exits
 *
 * @param section   The section name (e.g. `players`)
 * @param expected  The expected key character
 * @param got       The actual key character found
 * @effect          Writes an error message to `stderr` and terminates the
 *                  program with exit code 1
 */
void report_wrong_section_key(const char *section, char expected, char got);

/**
 * Reports an "empty player name" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_empty_player_name(int p);

/**
 * Reports a "duplicate player name" error and exits
 *
 * @param name  The duplicate name
 * @effect      Writes an error message to `stderr` and terminates the program
 *              with exit code 1
 */
void report_duplicate_player_name(const char *name);

/**
 * Reports an "invalid current player key" error and exits
 *
 * @param c  The invalid current player index
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_current_key(int c);

/**
 * Reports an "invalid board_state value" error and exits
 *
 * @param s  The invalid state character
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_board_state_value(char s);

/**
 * Reports an "invalid board value" error and exits
 *
 * @param v  The invalid card value
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_board_value(int v);

/**
 * Reports a "taken board position not in trios" error and exits
 *
 * @param pos  The 1-based board position
 * @param v    The card value at that position
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_taken_board_not_in_trios(int pos, int v);

/**
 * Reports an "invalid hand value" error and exits
 *
 * @param v  The invalid card value
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_hand_value(int v);

/**
 * Reports a "hand not sorted" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_hand_not_sorted(int p);

/**
 * Reports an "invalid trios value" error and exits
 *
 * @param v  The invalid card value
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_trios_value(int v);

/**
 * Reports a "trios not sorted" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_trios_not_sorted(int p);

/**
 * Reports an "invalid known lowest value" error and exits
 *
 * @param v  The invalid value
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_known_lowest_value(int v);

/**
 * Reports a "known_lowest exceeds hand size" error and exits
 *
 * @param p   The player index (0=a, 1=b, 2=c)
 * @param lo  The known_lowest value
 * @param sz  The hand size
 * @effect    Writes an error message to `stderr` and terminates the program
 *            with exit code 1
 */
void report_known_lowest_exceeds_hand(int p, int lo, int sz);

/**
 * Reports an "invalid known highest value" error and exits
 *
 * @param v  The invalid value
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_invalid_known_highest_value(int v);

/**
 * Reports a "known_highest exceeds hand size" error and exits
 *
 * @param p   The player index (0=a, 1=b, 2=c)
 * @param hi  The known_highest value
 * @param sz  The hand size
 * @effect    Writes an error message to `stderr` and terminates the program
 *            with exit code 1
 */
void report_known_highest_exceeds_hand(int p, int hi, int sz);

/**
 * Reports a "missing lowest in known section" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_known_missing_lowest(int p);

/**
 * Reports a "duplicate lowest in known section" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_known_duplicate_lowest(int p);

/**
 * Reports a "missing highest in known section" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_known_missing_highest(int p);

/**
 * Reports a "duplicate highest in known section" error and exits
 *
 * @param p  The player index (0=a, 1=b, 2=c)
 * @effect   Writes an error message to `stderr` and terminates the program
 *           with exit code 1
 */
void report_known_duplicate_highest(int p);

/**
 * Reports an "invalid turn action" error and exits
 *
 * @param action  The invalid action string
 * @effect        Writes an error message to `stderr` and terminates the
 *                program with exit code 1
 */
void report_invalid_turn_action(const char *action);

/**
 * Reports a "turn action values mismatch" error and exits
 *
 * @param v0  The value revealed by the first action
 * @param v1  The value revealed by the second action
 * @effect    Writes an error message to `stderr` and terminates the program
 *            with exit code 1
 */
void report_turn_values_mismatch(int v0, int v1);

/**
 * Reports a "wrong card count" error and exits
 *
 * @param v      The card value
 * @param count  The actual count found
 * @effect       Writes an error message to `stderr` and terminates the program
 *               with exit code 1
 */
void report_wrong_card_count(int v, int count);

/**
 * Reports a "missing direction" error and exits
 *
 * @effect  Writes an error message to `stderr` and terminates the program with
 *          exit code 1
 */
void report_missing_direction(void);

/**
 * Reports an "invalid direction" error and exits
 *
 * @param dir  The invalid direction string
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_invalid_direction(const char *dir);

/**
 * Reports a "missing board position" error and exits
 *
 * @effect  Writes an error message to `stderr` and terminates the program with
 *          exit code 1
 */
void report_missing_board_position(void);

/**
 * Reports an "invalid board position" error and exits
 *
 * @param pos  The invalid position string
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_invalid_board_position(const char *pos);

/**
 * Reports a "board position already taken" error and exits
 *
 * @param pos  The 1-based board position
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_board_position_already_taken(int pos);

/**
 * Reports a "board position already flipped this turn" error and exits
 *
 * @param pos  The 1-based board position
 * @effect     Writes an error message to `stderr` and terminates the program
 *             with exit code 1
 */
void report_board_position_already_flipped(int pos);

/**
 * Reports a "player cannot ask themselves" error and exits
 *
 * @param player  The player key
 * @effect        Writes an error message to `stderr` and terminates the
 *                program with exit code 1
 */
void report_player_cannot_ask_self(char player);

/**
 * Reports a "no card left to reveal" error and exits
 *
 * @param player  The player key
 * @effect        Writes an error message to `stderr` and terminates the
 *                program with exit code 1
 */
void report_no_card_left_to_reveal(char player);

/**
 * Reports an "out of memory" error and exits
 *
 * @effect  Writes an error message to `stderr` and terminates the program with
 *          exit code 2
 */
void report_out_of_memory(void);

#endif

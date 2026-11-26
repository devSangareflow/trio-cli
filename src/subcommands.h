// Subcommands
//
// The execution of each subcommand of the program, once its arguments have
// been validated (see `trio.c`).

#ifndef SUBCOMMANDS_H
#define SUBCOMMANDS_H

// Initialization
// --------------

/**
 * Runs the init subcommand
 *
 * @effect  Reads an INIT stream from `stdin` and writes the resulting TRIO
 *          stream to `stdout`
 */
void subcommands_run_init(void);

// Queries
// -------

/**
 * Runs the actions subcommand
 *
 * @param types  The types of actions to print, as a combination of the
 *               `ACTION_*` flags (see `game_print_actions`)
 * @effect       Reads a TRIO stream from `stdin` and writes the actions of
 *               the given types that the current player can take to
 *               `stdout`, one per line
 */
void subcommands_run_actions(int types);

/**
 * Runs the board subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the board to `stdout`
 */
void subcommands_run_board(void);

/**
 * Runs the current subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the current player's
 *          name to `stdout`
 */
void subcommands_run_current(void);

/**
 * Runs the hand subcommand
 *
 * @param key  The player key (a, b or c)
 * @effect     Reads a TRIO stream from `stdin` and writes the player's hand to
 *             `stdout`
 */
void subcommands_run_hand(char key);

/**
 * Runs the known subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes each player's known
 *          cards to `stdout`
 */
void subcommands_run_known(void);

/**
 * Runs the players subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes each player's name to
 *          `stdout`
 */
void subcommands_run_players(void);

/**
 * Runs the score subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes each player's score to
 *          `stdout`
 */
void subcommands_run_score(void);

/**
 * Runs the trios subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes each player's collected
 *          trios to `stdout`
 */
void subcommands_run_trios(void);

/**
 * Runs the turn subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the current turn's
 *          actions to `stdout`
 */
void subcommands_run_turn(void);

/**
 * Runs the validate subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes `valid` to `stdout`
 */
void subcommands_run_validate(void);

/**
 * Runs the view subcommand
 *
 * @param key  The player key (a, b or c)
 * @effect     Reads a TRIO stream from `stdin` and writes the corresponding
 *             VIEW stream to `stdout`
 */
void subcommands_run_view(char key);

/**
 * Runs the winner subcommand
 *
 * @effect  Reads a TRIO stream from `stdin` and writes the winner's name to
 *          `stdout`
 */
void subcommands_run_winner(void);

// Actions
// -------

/**
 * Runs the ask subcommand
 *
 * @param key        The key of the player to ask (a, b or c)
 * @param direction  The direction to reveal (`lowest` or `highest`)
 * @effect           Reads a TRIO stream from `stdin` and writes the result to
 *                   `stdout`; terminates the program if the player asks
 *                   themselves or has no card left to reveal
 */
void subcommands_run_ask(char key, const char *direction);

/**
 * Runs the flip subcommand
 *
 * @param pos  The 1-based board position to flip
 * @effect     Reads a TRIO stream from `stdin` and writes the result to
 *             `stdout`; terminates the program if the position is taken or
 *             was already flipped during the current turn
 */
void subcommands_run_flip(int pos);

/**
 * Runs the show subcommand
 *
 * @param direction  The direction to reveal (`lowest` or `highest`)
 * @effect           Reads a TRIO stream from `stdin` and writes the result to
 *                   `stdout`; terminates the program if the current player
 *                   has no card left to reveal
 */
void subcommands_run_show(const char *direction);

#endif

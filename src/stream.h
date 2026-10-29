// Stream
//
// The text formats read on stdin and written on stdout:
//
// - INIT streams, describing the initial configuration of a game
// - TRIO streams, describing the complete state of a game
// - VIEW streams, describing what a player can see of a game
//
// A TRIO stream is validated when it is read: first its structure, then the
// consistency of the game it describes (see `game_validate`).

#ifndef STREAM_H
#define STREAM_H

#include "game.h"

// Reading
// -------

/**
 * Reads an INIT stream from stdin into a game, without validating it
 *
 * @param game  The game to populate
 * @effect      Reads a stream from `stdin`
 */
void stream_read_init(struct Game *game);

/**
 * Reads and validates a TRIO stream from stdin into a game
 *
 * @param game  The game to populate
 * @effect      Reads a stream from `stdin`; writes an error message to
 *              `stderr` and terminates the program with exit code 1 if the
 *              stream is invalid (see the `report_*` functions)
 */
void stream_read_trio(struct Game *game);

// Writing
// -------

/**
 * Prints a full TRIO stream of the current game state to stdout
 *
 * @param game  The game state to print
 * @effect      Writes a full TRIO stream to `stdout`
 */
void stream_print_trio(const struct Game *game);

/**
 * Prints a player view (.trio.view stream) of the game state
 *
 * @param game    The game state to print
 * @param viewer  The index of the viewing player (0=a, 1=b, 2=c)
 * @effect        Writes a full VIEW stream to `stdout`
 */
void stream_print_view(const struct Game *game, int viewer);

#endif

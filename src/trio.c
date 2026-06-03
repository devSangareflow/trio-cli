#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Constants
// ---------

// The maximum length of a line read on stdin
#define MAX_LINE 50

// Subcommands
// -----------

/**
 * Runs the players subcommand
 */
void run_players(void) {
  char line[MAX_LINE];
  bool in_players = false;
  while (fgets(line, sizeof(line), stdin)) {
    if (strncmp(line, "players:", 8) == 0) {
      in_players = true;
    } else if (in_players) {
      if (line[0] != ' ') break;
      printf("%s", line + 2);
    }
  }
}

// Main
// ----

int main(int argc, char *argv[]) {
  if (argc > 1 && strcmp(argv[1], "players") == 0)
    run_players();
  else
    printf("Trio\n");
  return 0;
}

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

/**
 * Runs the current subcommand
 */
void run_current(void) {
  char line[MAX_LINE];
  char players[3][2];
  char names[3][MAX_LINE];
  int n = 0;
  char current_key[2] = "";
  bool in_players = false;
  while (fgets(line, sizeof(line), stdin)) {
    if (strncmp(line, "players:", 8) == 0) {
      in_players = true;
    } else if (in_players) {
      if (line[0] != ' ') {
        in_players = false;
        if (strncmp(line, "current: ", 9) == 0)
          strncpy(current_key, line + 9, 1);
      } else {
        strncpy(players[n], line + 2, 1);
        players[n][1] = '\0';
        char *name = line + 5;
        int len = strlen(name);
        if (len > 0 && name[len - 1] == '\n') name[len - 1] = '\0';
        strncpy(names[n], name, MAX_LINE - 1);
        n++;
      }
    } else if (strncmp(line, "current: ", 9) == 0) {
      strncpy(current_key, line + 9, 1);
    }
  }
  for (int i = 0; i < n; i++) {
    if (strncmp(players[i], current_key, 1) == 0) {
      printf("%s\n", names[i]);
      break;
    }
  }
}

// Main
// ----

int main(int argc, char *argv[]) {
  if (argc > 1 && strcmp(argv[1], "players") == 0)
    run_players();
  else if (argc > 1 && strcmp(argv[1], "current") == 0)
    run_current();
  else
    printf("Trio\n");
  return 0;
}

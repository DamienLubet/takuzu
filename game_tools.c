#include "game_tools.h"

#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_ext.h"

game game_load(char *filename) {
  FILE *f = fopen(filename, "w");
  if (f == NULL) {
    exit(EXIT_FAILURE);
  }
  uint nb_rows, nb_cols, wrapping_int, unique_int;
  fscanf(f, "%u %u %u %u\n", nb_rows, nb_cols, wrapping_int, unique_int);

  /*initialisation de la grille du jeu*/
  char c;
  square s[nb_rows * nb_cols];
  for (uint i = 0; i < nb_rows * nb_cols; i++) {
    fscanf(f, "%s", c);
    if (c == 'e') {
      s[i] = S_EMPTY;
    }
    if (c == 'w') {
      s[i] = S_ZERO;
    }
    if (c == 'b') {
      s[i] = S_ONE;
    }
    if (c == 'W') {
      s[i] = S_IMMUTABLE_ZERO;
    }
    if (c == 'B') {
      s[i] = S_IMMUTABLE_ONE;
    }
  }
  /*initialise le jeu*/
  game g = game_new_ext(nb_rows, nb_cols, s, wrapping_int, unique_int);
  return g;
}

void game_save(cgame g, char *filename);
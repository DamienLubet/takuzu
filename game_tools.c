#include "game_tools.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

game game_load(char *filename) {
  FILE *f = fopen(filename, "r");
  if (f == NULL) {
    exit(EXIT_FAILURE);
  }
  uint nb_rows, nb_cols, wrapping_int, unique_int;

  /*récoupérer les détails de jeu qui sont dans la première ligne */
  if (!fscanf(f, "%u %u %u %u\n", &nb_rows, &nb_cols, &wrapping_int,
              &unique_int)) {
    printf("Failed to read integer.\n");
    exit(EXIT_FAILURE);
  }

  /* si les paramètres ne sont pas valides on commence le jeu par default*/
  if (nb_rows <= 0 || nb_cols <= 0) {
    printf("invalid game parameters in the file !\n");
    printf("you start the default game !\n");
    game game_g = game_default();
    return game_g;
  }

  /*initialisation de la grille du jeu*/
  char c;
  uint k = 0;
  square s[nb_rows * nb_cols];
  for (uint i = 0; i < nb_rows * nb_cols; i++) {
    /* Pour sauter de ligne dargv[ans le file  */
    k++;
    if (k == nb_cols) {
      if (!fscanf(f, "%c\n", &c)) {
        printf("Failed to read integer.\n");
        exit(EXIT_FAILURE);
      }
      k = 0;
    } else {
      if (!fscanf(f, "%c", &c)) {
        printf("Failed to read integer.\n");
        exit(EXIT_FAILURE);
      }
    }
    if (c == 'e') {
      s[i] = S_EMPTY;
    } else if (c == 'w') {
      s[i] = S_ZERO;
    } else if (c == 'b') {
      s[i] = S_ONE;
    } else if (c == 'W') {
      s[i] = S_IMMUTABLE_ZERO;
    } else if (c == 'B') {
      s[i] = S_IMMUTABLE_ONE;
    } else if (!c) {
      s[i] = S_EMPTY;
    } else {
      printf("Error in the Square %d !\n", i);
    }
  }
  /*initialise le jeu*/
  game game_g = game_new_ext(nb_rows, nb_cols, s, wrapping_int, unique_int);
  fclose(f);
  return game_g;
}

void game_save(cgame g, char *filename) {
  FILE *f = fopen(filename, "w");
  if (f == NULL) {
    exit(EXIT_FAILURE);
  }
  int wrapping = (int)g->wrapping;
  int unique = (int)g->unique;
  fprintf(f, "%d %d %d %d\n", g->nb_rows, g->nb_cols, wrapping, unique);
  for (int i = 0; i < g->nb_rows; i++) {
    for (int j = 0; j < g->nb_cols; j++) {
      square square = game_get_square(g, i, j);
      if (square == S_EMPTY) {
        fprintf(f, "e");
      }
      if (square == S_ONE) {
        fprintf(f, "b");
      }
      if (square == S_ZERO) {
        fprintf(f, "w");
      }
      if (square == S_IMMUTABLE_ONE) {
        fprintf(f, "B");
      }
      if (square == S_IMMUTABLE_ZERO) {
        fprintf(f, "W");
      }
    }
    fprintf(f, "\n");
  }
  fclose(f);
}

void search_solution(int pos, int len, game g, game solution,
                     unsigned long *count, int *stop) {
  if (pos == len) {
    if (game_is_over(g)) {
      (*count)++;          // nb solution + 1
      if ((*stop) == 1) {  // si stop actif
        (*stop) = -1;      // arrêt du programme
        // copie g dans solution
        for (int i = 0; i < g->nb_rows; i++) {
          for (int j = 0; j < g->nb_cols; j++) {
            game_set_square(solution, i, j, game_get_square(g, i, j));
          }
        }
      }
    }
    return;
  }
  uint i = pos % g->nb_cols;
  uint j = pos / g->nb_cols;

  // vérifie si la case est un immutable
  while (game_is_immutable(g, i, j) && pos < len - 1) {
    pos++;
    i = pos % g->nb_cols;
    j = pos / g->nb_cols;
  }

  // vérifie si le jeu est gagné si derniere case immutable
  if (pos == len - 1 && game_is_immutable(g, i, j)) {
    search_solution(pos + 1, len, g, solution, count, stop);
    return;
  }

  for (square k = S_ZERO; k <= S_ONE; k++) {
    game_set_square(g, i, j, k);
    if (game_has_error(g, i, j) == 0) {  // vérifie qu'il n'y a pas d'erreur
      search_solution(pos + 1, len, g, solution, count, stop);
      if ((*stop) == -1) {
        return;
      }
    }
  }
  game_set_square(g, i, j, S_EMPTY);
}

bool game_solve(game g) {
  game_restart(g);
  int stop = 1;  // arrête search_solution à la 1ere solution trouvé
  game solution = game_copy(g);
  long unsigned int count = 0;
  uint size = g->nb_cols * g->nb_rows;
  search_solution(0, size, solution, g, &count, &stop);
  game_delete(solution);
  return (count > 0);
}

uint game_nb_solutions(cgame g) {
  int stop = 0;  // ne s'arrête pas avant d'avoir fait toutes les possibilitées
  game g_test = game_copy(g);
  long unsigned int count = 0;
  uint size = g->nb_cols * g->nb_rows;
  search_solution(0, size, g_test, NULL, &count, &stop);
  game_delete(g_test);
  return count;
}

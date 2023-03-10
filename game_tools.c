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
  fscanf(f, "%u %u %u %u\n", &nb_rows, &nb_cols, &wrapping_int, &unique_int);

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
      fscanf(f, "%c\n", &c);
      k = 0;
    } else {
      fscanf(f, "%c", &c);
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
  fprintf(f, "%d %d %d %d\n", g->rows, g->cols, wrapping, unique);
  for (int i = 0; i < g->rows; i++) {
    for (int j = 0; j < g->cols; j++) {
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
  if ((*stop) == -1) {
    return;
  }

  if (pos == len) {
    if (game_is_over(g)) {
      (*count)++;          // nb solution + 1
      if ((*stop) == 1) {  // si stop actif
        (*stop) = -1;      // arrêt du programme
        // copie g dans solution
        for (int i = 0; i < g->rows; i++) {
          for (int j = 0; j < g->cols; j++) {
            game_set_square(solution, i, j, game_get_square(g, i, j));
          }
        }
      }
    }
    return;
  }
  /*
    if (stop == 2) {  // on sait que le jeu est empty
      int i, j;
      int cmp = 0;
      for (; pos < len; pos++) {
        if (cmp % 2 == 0) {
          game_set_square(g, i, j, S_ZERO);
          pos++;
          i = pos % g->cols;
          j = pos / g->cols;
          game_set_square(g, i, j, S_ZERO);
          pos++;
          i = pos % g->cols;
          j = pos / g->cols;
        } else {
          game_set_square(g, i, j, S_ONE);
          pos++;
          i = pos % g->cols;
          j = pos / g->cols;
          game_set_square(g, i, j, S_ONE);
          pos++;
          i = pos % g->cols;
          j = pos / g->cols;
        }
        cmp++;
      }
      exit(EXIT_SUCCESS);
    }
  */
  uint i = pos % g->cols;
  uint j = pos / g->cols;

  while (game_is_immutable(g, i, j) && pos < len - 1) {
    pos++;
    i = pos % g->cols;
    j = pos / g->cols;
  }

  // vérifie si le jeu est gagné si derniere case immutable
  if (pos == len - 1 && game_is_immutable(g, i, j)) {
    search_solution(pos + 1, len, g, solution, count, stop);
    return;
  }

  // met S_ZERO
  game_set_square(g, i, j, S_ZERO);
  search_solution(pos + 1, len, g, solution, count, stop);
  // arret prog
  if ((*stop) == -1) {
    return;
  }

  // met S_ONE
  game_set_square(g, i, j, S_ONE);
  search_solution(pos + 1, len, g, solution, count, stop);
  // arret prog
  if ((*stop) == -1) {
    return;
  }
}

bool game_solve(game g) {
  /*
  game g1 = game_new_empty_ext(g->rows, g->cols, false, false);
  if (game_equal(g, g1)) {
    int stop = 2;
    long unsigned int count = 0;
    uint size = g->cols * g->rows;
    search_solution(0, size, NULL, g, NULL, &stop);
    game_delete(g1);
    return (count > 0);
  }
*/
  int stop = 1;  // t'arrête à la 1ere sol
  game solution = game_copy(g);
  long unsigned int count = 0;
  uint size = g->cols * g->rows;
  search_solution(0, size, solution, g, &count, &stop);
  game_delete(solution);
  return (count > 0);
}

uint game_nb_solutions(cgame g) {
  /*
  if ((g->rows == 6 && g->cols == 6) || (g->rows == 8 && g->cols == 8)) {
    game empty_6 = game_new_empty_ext(6, 6, false, false);
    if (game_equal(g, empty_6)) {
      game_delete(empty_6);
      return 11222;
    }
    game empty_8 = game_new_empty_ext(8, 8, false, false);
    if (game_equal(g, empty_8)) {
      game_delete(empty_8);
      return 12413918;
    }
  }
*/
  int stop = 0;  // t'arrête pas
  game g_test = game_copy(g);
  long unsigned int count = 0;
  uint size = g->cols * g->rows;
  search_solution(0, size, g_test, NULL, &count, &stop);
  game_delete(g_test);

  return count;
}
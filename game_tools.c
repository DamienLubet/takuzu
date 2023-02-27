#include "game_tools.h"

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
    /* Pour sauter de ligne dans le file  */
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

bool game_solve(game g) {
  srand(time(NULL));
  game g_solve = game_copy(g);
  int coup;
  square s;
  /*version itérative*/
  /*while(true){
    for(uint i=0; i<g->rows; i++){
      for(uint j=0; j<g->cols; j++){
        coup = rand() % 2;
        if(coup == 0){
          s = S_ZERO;
        }else{
          s = S_ONE;
        }
        if(game_check_move(g_solve, i, j, s)){
          if(game_has_error(g, i, j) == 0){
            game_set_square(g, i, j, s);
          }
        }
      }
    }
    if(game_is_over(g_solve) == true){
      break;
    }
  }
  game_print(g_solve);
  return true;*/

  /*version récursive*/
  for (uint i = 0; i < g->rows; i++) {
    for (uint j = 0; j < g->cols; j++) {
      coup = rand() % 2;
      if (coup == 0) {
        s = S_ZERO;
      } else {
        s = S_ONE;
      }
      if (game_check_move(g_solve, i, j, s)) {
        game_set_square(g, i, j, s);
      }
    }
  }
  if (game_is_over(g_solve) == false) {
    return false || game_solve(g);
  } else {
    return true;
  }
}

uint game_nb_solutions(cgame g) {
  int nb_sol;
  game g_test = game_copy(g);
  /*si solution trouvé*/
  if (game_solve(g_test) == true) {
    return 1 + game_nb_solutions(g);
  } else {
    return 0;
  }
}
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"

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
    /* Pour sauter de ligne dans le file  */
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

void search_solution(game g) {
  assert(g);

  for (uint i = 0; i < g->rows; i++) {
    for (uint j = 0; j < g->cols; j++) {
    }
  }
}

bool game_solve(game g) {
  srand(time(NULL));
  game g_solve = game_copy(g);
  int coup;
  square s;
  /*version itérative*/
  /*while(true){
    for(uint i=0; i<g->rows; i++){
      for(uint j=0; j<g->cols; j++){
        coup = rand() % 2;
        if(coup == 0){
          s = S_ZERO;
        }else{
          s = S_ONE;
        }
        if(game_check_move(g_solve, i, j, s)){
          if(game_has_error(g, i, j) == 0){
            game_set_square(g, i, j, s);
          }
        }
      }
    }
    if(game_is_over(g_solve) == true){
      break;
    }
  }
  game_print(g_solve);
  return true;*/

  /*version récursive*/
  for (uint i = 0; i < g->rows; i++) {
    for (uint j = 0; j < g->cols; j++) {
      coup = rand() % 2;
      if (coup == 0) {
        s = S_ZERO;
      } else {
        s = S_ONE;
      }
      if (game_check_move(g_solve, i, j, s)) {
        game_set_square(g, i, j, s);
      }
    }
  }
  if (game_is_over(g_solve) == false) {
    return false || game_solve(g);
  } else {
    return true;
  }
}

uint game_nb_solutions(cgame g) {
  int nb_sol;
  game g_test = game_copy(g);
  /*si solution trouvé*/
  if (game_solve(g_test) == true) {
    return 1 + game_nb_solutions(g);
  } else {
    return 0;
  }
}

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_struct.h"

void game_print(cgame g) {
  assert(g != NULL);
  printf("   ");
  for (int k = 0; k < g->cols; k++) {
    printf("%d", k);
  }
  printf("\n");
  printf("   ");
  for (int p = 0; p < g->cols; p++) {
    printf("-");
  }
  printf("\n");
  for (uint i = 0; i < g->rows; i++) {
    printf("%d |", i);
    for (uint j = 0; j < g->cols; j++) {
      switch (game_get_square(g, i, j)) {
        case S_EMPTY:
          printf(" ");
          break;
        case S_ZERO:
          printf("w");
          break;
        case S_ONE:
          printf("b");
          break;
        case S_IMMUTABLE_ZERO:
          printf("W");
          break;
        case S_IMMUTABLE_ONE:
          printf("B");
          break;
      }
    }
    printf("|\n");
  }
  printf("   ");
  for (int p = 0; p < g->cols; p++) {
    printf("-");
  }
  printf("\n");
}

game game_default(void) {
  square s[DEFAULT_SIZE * DEFAULT_SIZE] = {
      S_EMPTY,          S_IMMUTABLE_ONE,  S_IMMUTABLE_ZERO, S_EMPTY,
      S_EMPTY,          S_EMPTY,          S_EMPTY,          S_EMPTY,
      S_EMPTY,          S_EMPTY,          S_EMPTY,          S_EMPTY,
      S_EMPTY,          S_IMMUTABLE_ZERO, S_EMPTY,          S_EMPTY,
      S_IMMUTABLE_ZERO, S_EMPTY,          S_EMPTY,          S_IMMUTABLE_ZERO,
      S_IMMUTABLE_ONE,  S_EMPTY,          S_EMPTY,          S_EMPTY,
      S_EMPTY,          S_EMPTY,          S_IMMUTABLE_ONE,  S_EMPTY,
      S_EMPTY,          S_IMMUTABLE_ZERO, S_EMPTY,          S_EMPTY,
      S_EMPTY,          S_EMPTY,          S_EMPTY,          S_IMMUTABLE_ZERO};
  game g = game_new(s);  // créer le jeu par défaut
  return g;
}

game game_default_solution(void) {
  square s[DEFAULT_SIZE * DEFAULT_SIZE] = {S_ZERO,
                                           S_IMMUTABLE_ONE,
                                           S_IMMUTABLE_ZERO,
                                           S_ONE,
                                           S_ZERO,
                                           S_ONE,
                                           S_ZERO,
                                           S_ONE,
                                           S_ONE,
                                           S_ZERO,
                                           S_ONE,
                                           S_ZERO,
                                           S_ONE,
                                           S_IMMUTABLE_ZERO,
                                           S_ZERO,
                                           S_ONE,
                                           S_IMMUTABLE_ZERO,
                                           S_ONE,
                                           S_ONE,
                                           S_IMMUTABLE_ZERO,
                                           S_IMMUTABLE_ONE,
                                           S_ZERO,
                                           S_ZERO,
                                           S_ONE,
                                           S_ZERO,
                                           S_ONE,
                                           S_IMMUTABLE_ONE,
                                           S_ZERO,
                                           S_ONE,
                                           S_IMMUTABLE_ZERO,
                                           S_ONE,
                                           S_ZERO,
                                           S_ZERO,
                                           S_ONE,
                                           S_ONE,
                                           S_IMMUTABLE_ZERO};
  game g = game_new(s);  // créer la solution du jeu par défaut
  return g;
}


#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.c"

void game_play(game g) { game_play_move(g, 0, 0, S_ZERO); }

bool test_game_play_move(void)
{
  game g = game_default();
  if (g == NULL) {
    game_delete(g);
    return false;
  }
  /*test si game play move place mal les coups joués*/
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_check_move(g, i, j, S_ZERO) == true) {
        game_play_move(g, i, j, S_ZERO);
        if (game_get_square(g, i, j) != S_ZERO) {
          game_delete(g);
          return false;
        }
      }
    }
  }
  /*test si game play move joue sur une case immutable*/
  /*
  game_restart(g);
  game_play_move(g, 0, 1, S_ONE);
  if(game_get_square(g, 0, 1) == S_ONE){
    game_delete(g);
    return false;
  }
  */
  game_delete(g);
  return true;
}

bool testv2_is_over_unique(void)
{
  uint nb_rows = 4;
  uint nb_cols = 8;
  square s[32] = {S_IMMUTABLE_ZERO, S_ZERO, S_ONE,  S_ONE,  S_ZERO, S_ONE, S_ONE,  S_ZERO, S_ZERO,
                  S_ZERO,           S_ONE,  S_ONE,  S_ZERO, S_ONE,  S_ONE, S_ZERO, S_ONE,  S_ONE,
                  S_ZERO,           S_ZERO, S_ONE,  S_ZERO, S_ZERO, S_ONE, S_ONE,  S_ONE,  S_ZERO,
                  S_ZERO,           S_ONE,  S_ZERO, S_ZERO, S_ONE};
  bool unique = true;
  game g = game_new_ext(nb_rows, nb_cols, s, false, unique);
  if (game_is_over(g) == true) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_is_over(void)
{
  game g = game_default();
  if (g == NULL) {
    game_delete(g);
    return false;
  }
  /*test si joue un coup*/
  game_play(g);
  if (game_is_over(g) == true) {
    game_delete(g);
    return false;
  }
  /*test sur la solution du jeu*/
  game g2 = game_default_solution();
  if (game_is_over(g2) == false) {
    game_delete(g);
    game_delete(g2);
    return false;
  }
  /*test sur une série de coups joués*/
  game g4 = game_default();
  game_play_move(g4, 0, 0, S_ZERO);
  game_play_move(g4, 0, 3, S_ZERO);
  game_play_move(g4, 0, 4, S_ONE);
  game_play_move(g4, 0, 5, S_ONE);
  game_play_move(g4, 1, 0, S_ZERO);
  game_play_move(g4, 1, 1, S_ZERO);
  game_play_move(g4, 1, 2, S_ZERO);
  game_play_move(g4, 1, 3, S_ONE);
  game_play_move(g4, 1, 4, S_ONE);
  game_play_move(g4, 1, 5, S_ONE);
  game_play_move(g4, 2, 0, S_ONE);
  game_play_move(g4, 2, 2, S_ZERO);
  game_play_move(g4, 2, 3, S_ONE);
  game_play_move(g4, 2, 5, S_ONE);
  game_play_move(g4, 3, 0, S_ONE);
  game_play_move(g4, 3, 3, S_ZERO);
  game_play_move(g4, 3, 4, S_ONE);
  game_play_move(g4, 3, 5, S_ZERO);
  game_play_move(g4, 4, 0, S_ONE);
  game_play_move(g4, 4, 1, S_ONE);
  game_play_move(g4, 4, 3, S_ZERO);
  game_play_move(g4, 4, 4, S_ZERO);
  game_play_move(g4, 5, 0, S_ZERO);
  game_play_move(g4, 5, 1, S_ONE);
  game_play_move(g4, 5, 2, S_ONE);
  game_play_move(g4, 5, 3, S_ONE);
  game_play_move(g4, 5, 4, S_ZERO);
  if (game_is_over(g4) == true) {
    game_delete(g);
    game_delete(g2);
    game_delete(g4);
    return false;
  }
  /*test si modif de la solution*/
  game g3 = game_default_solution();
  game_play_move(g3, 0, 4, S_ONE);
  if (game_is_over(g3) == true) {
    game_delete(g);
    game_delete(g2);
    game_delete(g4);
    game_delete(g3);
    return false;
  }
  uint nb_rows = 4;
  uint nb_cols = 8;
  square s[32] = {S_IMMUTABLE_ZERO, S_ZERO, S_ONE,  S_ONE,  S_ZERO, S_ONE, S_ONE,  S_ZERO, S_ZERO,
                  S_ZERO,           S_ONE,  S_ONE,  S_ZERO, S_ONE,  S_ONE, S_ZERO, S_ONE,  S_ONE,
                  S_ZERO,           S_ZERO, S_ONE,  S_ZERO, S_ZERO, S_ONE, S_ONE,  S_ONE,  S_ZERO,
                  S_ZERO,           S_ONE,  S_ZERO, S_ZERO, S_ONE};
  bool unique = true;
  game g5 = game_new_ext(nb_rows, nb_cols, s, false, unique);
  if (game_is_over(g5) == true) {
    game_delete(g5);
    return false;
  }
  game_delete(g);
  game_delete(g2);
  game_delete(g4);
  game_delete(g3);
  game_delete(g5);
  return true;
}

bool test_game_restart(void)
{
  game g = game_default();
  if (g == NULL) {
    game_delete(g);
    return false;
  }
  game_play(g);
  game_restart(g);
  if (g == NULL) {
    game_delete(g);
    return false;
  }
  /*test s'il reste des coups joués*/
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_square(g, i, j) == S_ONE || game_get_square(g, i, j) == S_ZERO) {
        game_delete(g);
        return false;
      }
    }
  }
  /*test si restart efface l'historique*/
  /*
  game_play_move(g, 0, 1, S_ZERO);
  game_play_move(g, 0, 3, S_ZERO);
  game_restart(g);*/
  if(queue_is_empty(g->q) != true && queue_is_empty(g->p) != true){
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_print(void)
{
  game g = game_default();
  if (g == NULL) {
    game_delete(g);
    return false;
  }
  game_print(g);
  return true;
}

bool test_game_default(void)
{
  game g = game_default();
  if (g == NULL) {
    game_delete(g);
    return false;
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_square(g, i, j) == S_ONE || game_get_square(g, i, j) == S_ZERO) {
        game_delete(g);
        return false;
      }
    }
  }
  if(game_is_wrapping(g) == true || game_is_unique(g) == true){
    game_delete(g);
    return false;
  }
  if(game_nb_cols(g) != DEFAULT_SIZE || game_nb_rows(g) != DEFAULT_SIZE){
    game_delete(g);
    return false;
  }
  if (game_get_square(g, 0, 1) != S_IMMUTABLE_ONE) {
    game_delete(g);
    return false;
  }
  if (game_get_square(g, 0, 2) != S_IMMUTABLE_ZERO) {
    game_delete(g);
    return false;
  }
  if (game_get_square(g, 2, 1) != S_IMMUTABLE_ZERO) {
    game_delete(g);
    return false;
  }
  if (game_get_square(g, 2, 4) != S_IMMUTABLE_ZERO) {
    game_delete(g);
    return false;
  }
  if (game_get_square(g, 3, 1) != S_IMMUTABLE_ZERO) {
    game_delete(g);
    return false;
  }
  if (game_get_square(g, 3, 2) != S_IMMUTABLE_ONE) {
    game_delete(g);
    return false;
  }
  if (game_get_square(g, 4, 2) != S_IMMUTABLE_ONE) {
    game_delete(g);
    return false;
  }
  if (game_get_square(g, 4, 5) != S_IMMUTABLE_ZERO) {
    game_delete(g);
    return false;
  }
  if (game_get_square(g, 5, 5) != S_IMMUTABLE_ZERO) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_default_solution(void)
{
  game solve = game_default_solution();
  if (solve == NULL) {
    game_delete(solve);
    return false;
  }
  if(game_is_wrapping(solve) == true || game_is_unique(solve) == true){
    game_delete(solve);
    return false;
  }
  if(game_nb_cols(solve) != DEFAULT_SIZE || game_nb_rows(solve) != DEFAULT_SIZE){
    game_delete(solve);
    return false;
  }
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_square(solve, i, j) == S_EMPTY) {
        game_delete(solve);
        return false;
      }
    }
  }
  if (game_get_square(solve, 0, 0) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 0, 1) != S_IMMUTABLE_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 0, 2) != S_IMMUTABLE_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 0, 3) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 0, 4) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 0, 5) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 1, 0) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 1, 1) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 1, 2) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 1, 3) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 1, 4) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 1, 5) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 2, 0) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 2, 1) != S_IMMUTABLE_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 2, 2) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 2, 3) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 2, 4) != S_IMMUTABLE_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 2, 5) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 3, 0) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 3, 1) != S_IMMUTABLE_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 3, 2) != S_IMMUTABLE_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 3, 3) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 3, 4) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 3, 5) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 4, 0) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 4, 1) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 4, 2) != S_IMMUTABLE_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 4, 3) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 4, 4) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 4, 5) != S_IMMUTABLE_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 5, 0) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 5, 1) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 5, 2) != S_ZERO) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 5, 3) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 5, 4) != S_ONE) {
    game_delete(solve);
    return false;
  }
  if (game_get_square(solve, 5, 5) != S_IMMUTABLE_ZERO) {
    game_delete(solve);
    return false;
  }
  game_delete(solve);
  return true;
}

bool test_game_nb_cols()
{
  uint nb_rows = 6;
  uint nb_cols = 6;
  game g = game_new_empty_ext(nb_rows, nb_cols, true, true);
  if (g == NULL) {
    game_delete(g);
    return false;
  }
  if (game_nb_cols(g) != nb_cols) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_is_wrapping()
{
  uint nb_rows = 6;
  uint nb_cols = 8;
  game g = game_new_empty_ext(nb_rows, nb_cols, true, true);
  if (g == NULL) {
    game_delete(g);
    return false;
  }
  if (game_is_wrapping(g) == false) {
    game_delete(g);
    return false;
  } else {
    game_delete(g);
    return true;
  }
}

bool test_game_is_unique()
{
  uint nb_rows = 6;
  uint nb_cols = 8;
  game g = game_new_empty_ext(nb_rows, nb_cols, true, true);
  if (g == NULL) {
    game_delete(g);
    return false;
  }
  if (game_is_unique(g) == false) {
    game_delete(g);
    return false;
  } else {
    game_delete(g);
    return true;
  }
}

bool testv2_is_over_wrapping(void)
{
  uint nb_rows = 4;
  uint nb_cols = 8;
  square s[32] = {S_IMMUTABLE_ZERO, S_ZERO, S_ONE,  S_ONE,  S_ZERO, S_ONE, S_ONE,  S_ZERO, S_ZERO,
                  S_ZERO,           S_ONE,  S_ONE,  S_ZERO, S_ONE,  S_ONE, S_ZERO, S_ONE,  S_ONE,
                  S_ZERO,           S_ZERO, S_ONE,  S_ZERO, S_ZERO, S_ONE, S_ONE,  S_ONE,  S_ZERO,
                  S_ZERO,           S_ONE,  S_ZERO, S_ZERO, S_ONE};
  bool wrapping = true;
  game g = game_new_ext(nb_rows, nb_cols, s, wrapping, false);
  if (game_is_over(g) == true) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

int main(int argc, char* argv[])
{
  if (argc < 2) {
    fprintf(stderr, "Invalid parameters\n");
    return EXIT_FAILURE;
  }
  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "test_game_play_move") == 0) {
      if (test_game_play_move() == false) {
        return EXIT_FAILURE;
      }
    }
    if (strcmp(argv[i], "test_game_defaulf") == 0) {
      if (test_game_default() == false) {
        return EXIT_FAILURE;
      }
    }
    if (strcmp(argv[i], "test_game_default_solution") == 0) {
      if (test_game_default_solution() == false) {
        return EXIT_FAILURE;
      }
    }
    if (strcmp(argv[i], "test_game_is_over") == 0) {
      if (test_game_is_over() == false) {
        return EXIT_FAILURE;
      }
    }
    if (strcmp(argv[i], "test_game_print") == 0) {
      if (test_game_print() == false) {
        return EXIT_FAILURE;
      }
    }
    if (strcmp(argv[i], "test_game_restart") == 0) {
      if (test_game_restart() == false) {
        return EXIT_FAILURE;
      }
    }
    if (strcmp(argv[i], "test_game_nb_cols") == 0) {
      if (test_game_nb_cols() == false) {
        return EXIT_FAILURE;
      }
    }
    if (strcmp(argv[i], "test_game_is_wrapping") == 0) {
      if (test_game_is_wrapping() == false) {
        return EXIT_FAILURE;
      }
    }
    if (strcmp(argv[i], "test_game_is_unique") == 0) {
      if (test_game_is_unique() == false) {
        return EXIT_FAILURE;
      }
    }
    if (strcmp(argv[i], "testv2_is_over_unique") == 0) {
      if (testv2_is_over_unique() == false) {
        return EXIT_FAILURE;
      }
    }
    if (strcmp(argv[i], "testv2_is_over_wrapping") == 0) {
      if (testv2_is_over_wrapping() == false) {
        return EXIT_FAILURE;
      }
    }
  }
  return EXIT_SUCCESS;
}
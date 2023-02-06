#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

void game_play(game g) { game_play_move(g, 0, 0, S_ZERO); }

bool test_game_play_move(void) {
  /*Teste si la fonction place bien un coup joué*/
  game g = game_default();
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_check_move(g, i, j, S_ZERO) == true) {
        game_play_move(g, i, j, S_ZERO);
        if (game_get_square(g, i, j) != S_ZERO) {
          return false;
        }
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_is_over(void) {
  /*Teste si la fonction renvoie le bon état de fin du jeu*/
  game g = game_default();
  game_play(g);
  bool win = game_is_over(g);
  game g2 = game_default_solution();
  bool win2 = game_is_over(g2);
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
  bool win4 = game_is_over(g4);
  game g3 = game_default_solution();
  game_play_move(g3, 0, 4, S_ONE);
  bool win3 = game_is_over(g3);
  game_delete(g);
  game_delete(g2);
  game_delete(g4);
  game_delete(g3);
  if (win == true || win2 == false || win4 == true || win3 == true) {
    return false;
  }
  return true;
}

bool test_game_restart(void) {
  /*Teste si la fonction réinitialise bien le jeu*/
  game g = game_default();
  game_play(g);
  game_restart(g);
  square s;
  // vérifie qu'il n'y a pas de S_ONE ou de S_ZERO
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      s = game_get_square(g, i, j);
      if (s == S_ONE || s == S_ZERO) {
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}

// vérifie que game_restart supprime l'historique
bool testv2_game_restart_historique() {
  game g = game_default();
  game_play(g);                    // w 0 0
  game_play_move(g, 0, 0, S_ONE);  // b 0 0
  game_play_move(g, 1, 0, S_ONE);  // b 1 0
  game_undo(g);                    //(annulé) b 1 0
  game_restart(g);
  game_redo(g);
  if (game_get_square(g, 1, 0) == S_ONE) {
    game_delete(g);
    return false;
  }
  game_undo(g);
  if (game_get_square(g, 0, 0) == S_ONE) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_print(void) {
  /*Teste si la fonction fonctionne (pas de segfault)*/
  game g = game_default();
  game_print(g);
  game_delete(g);
  return true;
}

bool test_game_default(void) {
  /*Teste si la fonction renvoie le bon jeu par défaut*/
  game g = game_default();
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_square(g, i, j) == S_ONE ||
          game_get_square(g, i, j) == S_ZERO) {
        return false;
      }
    }
  }
  if (game_get_square(g, 0, 1) != S_IMMUTABLE_ONE ||
      game_get_square(g, 0, 2) != S_IMMUTABLE_ZERO ||
      game_get_square(g, 2, 1) != S_IMMUTABLE_ZERO ||
      game_get_square(g, 2, 4) != S_IMMUTABLE_ZERO ||
      game_get_square(g, 3, 1) != S_IMMUTABLE_ZERO ||
      game_get_square(g, 3, 2) != S_IMMUTABLE_ONE ||
      game_get_square(g, 4, 2) != S_IMMUTABLE_ONE ||
      game_get_square(g, 4, 5) != S_IMMUTABLE_ZERO ||
      game_get_square(g, 5, 5) != S_IMMUTABLE_ZERO) {
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_default_solution(void) {
  /*Teste si la fonction renvoie la bonne solution par défaut*/
  game solve = game_default_solution();
  square s;
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      s = game_get_square(solve, i, j);
      if (s == S_EMPTY) {
        return false;
      }
    }
  }
  if (game_get_square(solve, 0, 0) != S_ZERO ||
      game_get_square(solve, 0, 1) != S_IMMUTABLE_ONE ||
      game_get_square(solve, 0, 2) != S_IMMUTABLE_ZERO ||
      game_get_square(solve, 0, 3) != S_ONE ||
      game_get_square(solve, 0, 4) != S_ZERO ||
      game_get_square(solve, 0, 5) != S_ONE ||
      game_get_square(solve, 1, 0) != S_ZERO ||
      game_get_square(solve, 1, 1) != S_ONE ||
      game_get_square(solve, 1, 2) != S_ONE ||
      game_get_square(solve, 1, 3) != S_ZERO ||
      game_get_square(solve, 1, 4) != S_ONE ||
      game_get_square(solve, 1, 5) != S_ZERO ||
      game_get_square(solve, 2, 0) != S_ONE ||
      game_get_square(solve, 2, 1) != S_IMMUTABLE_ZERO ||
      game_get_square(solve, 2, 2) != S_ZERO ||
      game_get_square(solve, 2, 3) != S_ONE ||
      game_get_square(solve, 2, 4) != S_IMMUTABLE_ZERO ||
      game_get_square(solve, 2, 5) != S_ONE ||
      game_get_square(solve, 3, 0) != S_ONE ||
      game_get_square(solve, 3, 1) != S_IMMUTABLE_ZERO ||
      game_get_square(solve, 3, 2) != S_IMMUTABLE_ONE ||
      game_get_square(solve, 3, 3) != S_ZERO ||
      game_get_square(solve, 3, 4) != S_ZERO ||
      game_get_square(solve, 3, 5) != S_ONE ||
      game_get_square(solve, 4, 0) != S_ZERO ||
      game_get_square(solve, 4, 1) != S_ONE ||
      game_get_square(solve, 4, 2) != S_IMMUTABLE_ONE ||
      game_get_square(solve, 4, 3) != S_ZERO ||
      game_get_square(solve, 4, 4) != S_ONE ||
      game_get_square(solve, 4, 5) != S_IMMUTABLE_ZERO ||
      game_get_square(solve, 5, 0) != S_ONE ||
      game_get_square(solve, 5, 1) != S_ZERO ||
      game_get_square(solve, 5, 2) != S_ZERO ||
      game_get_square(solve, 5, 3) != S_ONE ||
      game_get_square(solve, 5, 4) != S_ONE ||
      game_get_square(solve, 5, 5) != S_IMMUTABLE_ZERO) {
    return false;
  }
  game_delete(solve);
  return true;
}

bool test_game_nb_cols() { /*Teste si la fonction renvoie le bon nombre de
                              colonnes*/
  uint nb_rows = 6;
  uint nb_cols = 6;
  game g = game_new_empty_ext(nb_rows, nb_cols, true, true);
  uint x = game_nb_cols(g);
  game_delete(g);
  if (x != nb_cols) {
    return false;
  }
  return true;
}

bool test_game_is_wrapping() { /*Teste si la fonction renvoie le bon état de
                                  l'option wrapping*/
  uint nb_rows = 6;
  uint nb_cols = 8;
  game g = game_new_empty_ext(nb_rows, nb_cols, true, true);
  bool x = game_is_wrapping(g);
  game_delete(g);
  if (x == false) {
    return false;
  } else {
    return true;
  }
}

bool test_game_is_unique() { /*Teste si la fonction renvoie le bon état de
                                l'option unique*/
  uint nb_rows = 6;
  uint nb_cols = 8;
  game g = game_new_empty_ext(nb_rows, nb_cols, true, true);
  bool x = game_is_unique(g);
  game_delete(g);
  if (x == false) {
    return false;
  } else {
    return true;
  }
}

bool testv2_is_over_unique(void) { /*Teste si la fonction game_is_over prend en
                                      compte l'option unique*/
  uint nb_rows = 4;
  uint nb_cols = 8;
  square s[32] = {S_IMMUTABLE_ZERO,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ZERO,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ZERO,
                  S_ONE,
                  S_ZERO,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ZERO,
                  S_ONE,
                  S_ZERO,
                  S_ZERO,
                  S_ONE};
  game g = game_new_ext(nb_rows, nb_cols, s, false, true);
  bool win = game_is_over(g);
  game_delete(g);
  if (win == true) {
    return false;
  }
  return true;
}

bool testv2_is_over_wrapping(void) { /*Teste si la fonction game_is_over prend
                                        en compte l'option wrapping*/
  uint nb_rows = 4;
  uint nb_cols = 8;
  square s[32] = {S_IMMUTABLE_ZERO,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ZERO,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ZERO,
                  S_ONE,
                  S_ZERO,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ZERO,
                  S_ONE,
                  S_ZERO,
                  S_ZERO,
                  S_ONE};
  bool wrapping = true;
  game g = game_new_ext(nb_rows, nb_cols, s, wrapping, false);
  bool win = game_is_over(g);
  game_delete(g);
  if (win == true) {
    return false;
  }
  return true;
}

bool test_game_load_default(void) {
  game g = game_default();
  game_save(g, "default.txt");
  game defaut = game_load("default.txt");
  if (game_nb_rows(g) != game_nb_rows(defaut) ||
      game_nb_cols(g) != game_nb_cols(defaut) ||
      game_is_wrapping(g) != game_is_wrapping(defaut) ||
      game_is_unique(g) != game_is_unique(defaut)) {
    return false;
  }
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_get_square(g, i, j) != game_get_square(defaut, i, j)) {
        return false;
      }
    }
  }
  game_delete(defaut);
  game_delete(g);
  return true;
}

/*Teste si le jeu a bien chargé le fichier*/
bool test_game_load_solution(void) {
  game solve = game_default_solution();
  game_save(solve, "solution.txt");
  game g = game_load("solution.txt");
  if (game_nb_rows(g) != game_nb_rows(solve) ||
      game_nb_cols(g) != game_nb_cols(solve) ||
      game_is_wrapping(g) != game_is_wrapping(solve) ||
      game_is_unique(g) != game_is_unique(solve)) {
    return false;
  }
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_get_square(g, i, j) != game_get_square(solve, i, j)) {
        return false;
      }
    }
  }
  game_delete(solve);
  game_delete(g);
  return true;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Invalid parameters\n");
    return EXIT_FAILURE;
  }
  bool ok = false;
  if (strcmp(argv[1], "test_game_play_move") == 0) {
    ok = test_game_play_move();
  } else if (strcmp(argv[1], "test_game_default") == 0) {
    ok = test_game_default();
  } else if (strcmp(argv[1], "test_game_default_solution") == 0) {
    ok = test_game_default_solution();
  } else if (strcmp(argv[1], "test_game_is_over") == 0) {
    ok = test_game_is_over();
  } else if (strcmp(argv[1], "test_game_print") == 0) {
    ok = test_game_print();
  } else if (strcmp(argv[1], "test_game_restart") == 0) {
    ok = test_game_restart();
  } else if (strcmp(argv[1], "test_game_nb_cols") == 0) {
    ok = test_game_nb_cols();
  } else if (strcmp(argv[1], "test_game_is_wrapping") == 0) {
    ok = test_game_is_wrapping();
  } else if (strcmp(argv[1], "test_game_is_unique") == 0) {
    ok = test_game_is_unique();
  } else if (strcmp(argv[1], "testv2_is_over_unique") == 0) {
    ok = testv2_is_over_unique();
  } else if (strcmp(argv[1], "testv2_is_over_wrapping") == 0) {
    ok = testv2_is_over_wrapping();
  } else if (strcmp(argv[1], "testv2_game_restart_historique") == 0) {
    ok = testv2_game_restart_historique();
  } else if (strcmp(argv[1], "test_game_load_default") == 0) {
    ok = test_game_load_default();
  } else if (strcmp(argv[1], "test_game_load_solution") == 0) {
    ok = test_game_load_solution();
  } else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }
  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}

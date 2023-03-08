#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"


/**************** PLAY_CHECK_MOVE ***************************/

bool test_game_check_move() {
  game g = game_default();
  game_set_square(g, 0, 0, S_ONE);  // w 0 0
  // Test check_move sur une case non vide et non immutable
  if (game_check_move(g, 0, 0, S_EMPTY) == false &&
      game_check_move(g, 0, 0, S_ONE) == false &&
      game_check_move(g, 0, 0, S_ZERO) == false) {
    game_delete(g);
    return false;
  }
  // Test check_move sur un immutable
  if (game_check_move(g, 0, 1, S_EMPTY) != false &&
      game_check_move(g, 0, 1, S_ONE) != false &&
      game_check_move(g, 0, 1, S_ZERO) != false) {
    game_delete(g);
    return false;
  }
  // Test check_move si on joue un immutable
  if (game_check_move(g, 0, 0, S_IMMUTABLE_ONE) != false &&
      game_check_move(g, 0, 0, S_IMMUTABLE_ZERO) != false) {
    game_delete(g);
    return false;
  }
  // Test check_move sur une case vide
  if (game_check_move(g, 0, 5, S_EMPTY) == false &&
      game_check_move(g, 0, 5, S_ONE) == false &&
      game_check_move(g, 0, 5, S_ZERO) == false) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

/**************** HAS_ERROR ***************************/

bool test_game_has_error() {
  // Test si il y a pas d'erreur dans game_default
  game g = game_default();
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_has_error(g, i, j) != 0) {
        return false;
      }
    }
  }
  game_delete(g);
  // Test + de 3 square identique sur une seule ligne/colonne
  game g2 = game_new_empty();
  game_set_square(g2, 0, 0, S_ONE);  // b 0 0
  game_set_square(g2, 0, 1, S_ONE);  // b 0 1
  game_set_square(g2, 0, 3, S_ONE);  // b 0 3
  game_set_square(g2, 0, 5, S_ONE);  // b 0 5
  int cj = 0, ci = 0;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_number(g2, i, j) == 1) {
        cj++;
      }
      if (cj > 3) {
        if (game_has_error(g2, i, j) == false) {
          return false;
        }
      }
      if (game_get_number(g2, i, j) == 0) {
        ci++;
      }
      if (ci > 3) {
        if (game_has_error(g2, i, j) == false) {
          return false;
        }
      }
      cj = 0;
      ci = 0;
    }
  }
  game_delete(g2);
  // Test si il y a 3 squares identique côte à côte
  game g3 = game_new_empty();
  game_set_square(g3, 0, 0, S_ONE);  // b 0 0
  game_set_square(g3, 0, 1, S_ONE);  // b 0 1
  game_set_square(g3, 0, 2, S_ONE);  // b 0 2
  for (int i = 0; i < DEFAULT_SIZE - 2; i++) {
    for (int j = 0; j < DEFAULT_SIZE - 2; j++) {
      if (game_get_number(g3, i, j) == 0 &&
          game_get_next_number(g3, i, j, RIGHT, 1) == 0 &&
          game_get_next_number(g3, i, j, RIGHT, 2) == 0) {
        if (game_has_error(g3, i, j) == false &&
            game_has_error(g3, i, j + 1) == false &&
            game_has_error(g3, i, j + 2) == false) {
          return false;
        }
      }
      if (game_get_number(g3, i, j) == 0 &&
          game_get_next_number(g3, i, j, DOWN, 1) == 0 &&
          game_get_next_number(g3, i, j, DOWN, 2) == 0) {
        if (game_has_error(g3, i, j) == false &&
            game_has_error(g3, i + 1, j) == false &&
            game_has_error(g3, i + 2, j) == false) {
          return false;
        }
      }
      if (game_get_number(g3, i, j) == 1 &&
          game_get_next_number(g3, i, j, RIGHT, 1) == 1 &&
          game_get_next_number(g3, i, j, RIGHT, 2) == 1) {
        if (game_has_error(g3, i, j) == false &&
            game_has_error(g3, i, j + 1) == false &&
            game_has_error(g3, i, j + 2) == false) {
          return false;
        }
      }
      if (game_get_number(g3, i, j) == 1 &&
          game_get_next_number(g3, i, j, DOWN, 1) == 1 &&
          game_get_next_number(g3, i, j, DOWN, 2) == 1) {
        if (game_has_error(g3, i, j) == false &&
            game_has_error(g3, i + 1, j) == false &&
            game_has_error(g3, i + 2, j) == false) {
          return false;
        }
      }
    }
  }
  game_delete(g3);
  return true;
}

// Test has_error avec option unique activé
bool testv2_game_has_error_unique() {
  uint rows = 4, cols = 4;
  // Test has_error avec option unique activé sur ligne
  game g = game_new_empty_ext(rows, cols, false, true);
  game_set_square(g, 0, 0, S_ONE);   // b 0 0
  game_set_square(g, 0, 2, S_ONE);   // b 0 2
  game_set_square(g, 0, 1, S_ZERO);  // w 0 1
  game_set_square(g, 0, 3, S_ZERO);  // w 0 3
  game_set_square(g, 2, 0, S_ONE);   // b 2 0
  game_set_square(g, 2, 2, S_ONE);   // b 2 2
  game_set_square(g, 2, 1, S_ZERO);  // w 2 1
  game_set_square(g, 2, 3, S_ZERO);  // w 2 3
  for (int j = 0; j < cols; j++) {
    if (game_has_error(g, 2, j) == 0 && game_has_error(g, 0, j)) {
      return false;
    }
  }
  game_delete(g);
  // Test has_error avec option unique activé sur colonne
  game g2 = game_new_empty_ext(rows, cols, false, true);
  game_set_square(g2, 0, 0, S_ONE);   // b 0 0
  game_set_square(g2, 2, 0, S_ONE);   // b 2 0
  game_set_square(g2, 1, 0, S_ZERO);  // w 1 0
  game_set_square(g2, 3, 0, S_ZERO);  // w 3 0
  game_set_square(g2, 0, 1, S_ONE);   // b 0 1
  game_set_square(g2, 2, 1, S_ONE);   // b 2 1
  game_set_square(g2, 1, 1, S_ZERO);  // w 1 1
  game_set_square(g2, 3, 1, S_ZERO);  // w 3 1
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < 2; j++) {
      if (game_has_error(g2, i, j) == 0) {
        return false;
      }
    }
  }
  game_delete(g2);
  return true;
}

// Test has_error avec option wrapping activé
bool testv2_game_has_error_wrapping() {
  uint rows = 4, cols = 4;
  game g = game_new_empty_ext(rows, cols, true, false);
  game_set_square(g, 0, 0, S_ONE);         // b 0 0
  game_set_square(g, 0, 1, S_ONE);         // b 0 1
  game_set_square(g, 0, cols - 1, S_ONE);  // b 0 3
  if (game_has_error(g, 0, 0) == 0 && game_has_error(g, 0, 1) == 0 &&
      game_has_error(g, 0, cols - 1) == 0) {
    return false;
  }
  game_delete(g);
  return true;
}

/**************** IS_IMMUTABLE ***************************/

bool test_game_is_immutable() {
  game g = game_default();
  bool test;
  bool test2;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if ((i == 0 && j == 1) || (i == 0 && j == 2) || (i == 2 && j == 1) ||
          (i == 2 && j == 4) || (i == 3 && j == 1) || (i == 3 && j == 2) ||
          (i == 4 && j == 2) || (i == 4 && j == 5) || (i == 5 && j == 5)) {
        // vérifie que la fonction retourne bien true pour les IMMUTABLES
        if (game_is_immutable(g, i, j) == true) {
          test = true;
        }
      }
      // Test qu'une case vide n'est pas immutable
      if (i == 0 && j == 0) {
        if (game_is_immutable(g, i, j) == false) {
          test2 = true;
        }
      }
    }
  }
  game_delete(g);
  if (test && test2) {
    return true;
  }
  return false;
}

/**************** IS_EMPTY ***************************/

bool test_game_is_empty() {
  game g = game_default();
  bool test1 = game_is_empty(g, 0, 0);   // e 0 0
  bool test2 = !game_is_empty(g, 0, 1);  // B 1 0
  game_set_square(g, 0, 0, S_ZERO);
  if (game_is_empty(g, 0, 0) != false) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  if (test1 && test2) {
    return true;
  }
  return false;
}

/**************** GET_NEXT_NUMBER ***************************/

bool test_game_get_next_number() {
  game g = game_new_empty();
  // Test game_get_next_number dans un jeu vide
  for (uint i = 0; i < DEFAULT_SIZE - 1; i++) {
    for (uint j = 0; j < DEFAULT_SIZE - 1; j++) {
      int number1 = game_get_next_number(g, i, j, RIGHT, 1);
      int number2 = game_get_next_number(g, i, j, DOWN, 1);
      if (number1 != -1 || number2 != -1) {
        return false;
      }
      if (i == 1) {
        int number3 = game_get_next_number(g, i, j, UP, 1);
        if (number3 != -1) {
          return false;
        }
      }
      if (j == 1) {
        int number4 = game_get_next_number(g, i, j, LEFT, 1);
        if (number4 != -1) {
          return false;
        }
      }
    }
  }
  // Tester get_next_number avec différentes valeurs et différentes cases du
  // tableau
  uint k = DEFAULT_SIZE / 2;
  uint f = DEFAULT_SIZE / 2;
  game_set_square(g, k, f, S_ONE);
  if (game_get_next_number(g, k + 1, f, UP, 1) != 1 ||
      game_get_next_number(g, k, f + 1, LEFT, 1) != 1) {
    return false;
  }
  uint i = DEFAULT_SIZE - 1;
  uint j = DEFAULT_SIZE - 1;
  game_set_square(g, i, j, S_IMMUTABLE_ONE);
  if (game_get_next_number(g, i - 1, j, DOWN, 1) != 1 ||
      game_get_next_number(g, i, j - 1, RIGHT, 1) != 1) {
    return false;
  }
  uint h = DEFAULT_SIZE - 1;
  game_set_square(g, 0, h, S_IMMUTABLE_ZERO);
  if (game_get_next_number(g, 0, h - 2, RIGHT, 2) != 0) {
    return false;
  }
  game_set_square(g, h, 0, S_ZERO);
  if (game_get_next_number(g, h - 2, 0, DOWN, 2) != 0) {
    return false;
  }
  game_delete(g);
  return true;
}

// Test game_get_next_number avec option wrapping activé
bool testv2_game_get_next_number_wrapping() {
  uint cols = 8, rows = 4;
  game g = game_new_empty_ext(rows, cols, true, false);
  game_set_square(g, 0, 0, S_ONE);
  game_set_square(g, 0, 1, S_ONE);
  game_set_square(g, 0, cols - 1, S_ONE);
  int x = game_get_next_number(g, 0, cols - 2, RIGHT, 2);
  if (x != 1) {
    return false;
  }
  game_delete(g);
  return true;
}

/**************** GET_NUMBER ***************************/

bool test_game_get_number() {
  game g = game_new_empty();
  // Test game_get_number dans un jeu vide
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      int number = game_get_number(g, i, j);
      if (number != -1) {
        game_delete(g);
        return false;
      }
    }
  }
  // Tester get_number avec différentes valeurs et différentes cases du tableau
  uint k = DEFAULT_SIZE / 2;
  uint f = DEFAULT_SIZE / 2;
  game_set_square(g, k, f, S_ONE);  // b 3 3
  if (game_get_number(g, k, f) != 1) {
    return false;
  }
  uint i = DEFAULT_SIZE - 1;
  uint j = DEFAULT_SIZE - 1;
  game_set_square(g, i, j, S_IMMUTABLE_ONE);  // B 5 5
  if (game_get_number(g, i, j) != 1) {
    return false;
  }
  uint h = DEFAULT_SIZE - 1;
  game_set_square(g, 0, h, S_IMMUTABLE_ZERO);  // W 0 5
  if (game_get_number(g, 0, h) != 0) {
    return false;
  }
  game_set_square(g, h, 0, S_ZERO);  // w 5 0
  if (game_get_number(g, h, 0) != 0) {
    return false;
  }
  game_delete(g);
  return true;
}

/**************** GET_NEXT_SQUARE ***************************/

bool test_game_get_next_square() {
  game g = game_new_empty();
  // Test game_get_next_square pour un jeu vide
  for (uint i = 0; i < DEFAULT_SIZE - 1; i++) {
    for (uint j = 0; j < DEFAULT_SIZE - 1; j++) {
      square square1 = game_get_next_square(g, i, j, RIGHT, 1);
      square square2 = game_get_next_square(g, i, j, DOWN, 1);
      if (square1 != S_EMPTY || square2 != S_EMPTY) {
        return false;
      }
      if (i == 1) {
        square square3 = game_get_next_square(g, i, j, UP, 1);
        if (square3 != S_EMPTY) {
          return false;
        }
      }
      if (j == 1) {
        square square4 = game_get_next_square(g, i, j, LEFT, 1);
        if (square4 != S_EMPTY) {
          return false;
        }
      }
    }
  }
  // Tester get_next_square avec différentes valeurs et différentes cases du
  // tableau
  uint k = DEFAULT_SIZE / 2;
  uint f = DEFAULT_SIZE / 2;
  game_set_square(g, k, f, S_ONE);
  if (game_get_next_square(g, k + 1, f, UP, 1) != S_ONE ||
      game_get_next_square(g, k, f + 1, LEFT, 1) != S_ONE) {
    return false;
  }
  uint i = DEFAULT_SIZE - 1;
  uint j = DEFAULT_SIZE - 1;
  game_set_square(g, i, j, S_IMMUTABLE_ONE);
  if (game_get_next_square(g, i - 1, j, DOWN, 1) != S_IMMUTABLE_ONE ||
      game_get_next_square(g, i, j - 1, RIGHT, 1) != S_IMMUTABLE_ONE) {
    return false;
  }
  uint h = DEFAULT_SIZE - 1;
  game_set_square(g, 0, h, S_IMMUTABLE_ZERO);
  if (game_get_next_square(g, 0, h - 2, RIGHT, 2) != S_IMMUTABLE_ZERO) {
    return false;
  }
  game_set_square(g, h, 0, S_ZERO);
  if (game_get_next_square(g, h - 2, 0, DOWN, 2) != S_ZERO) {
    return false;
  }
  game_delete(g);
  return true;
}

// Test game_get_next_square avec option wrapping activé// Test
// game_get_next_square avec option wrapping activé
bool testv2_game_get_next_square_wrapping() {
  uint cols = 8, rows = 4;
  game g = game_new_empty_ext(rows, cols, true, false);
  game_set_square(g, 0, 0, S_ONE);         // w 0 0
  game_set_square(g, 0, 1, S_ONE);         // w 0 1
  game_set_square(g, 0, cols - 1, S_ONE);  // w 0 7
  square x = game_get_next_square(g, rows - 1, 0, DOWN, 1);
  if (x != S_ONE) {
    return false;
  }
  game_delete(g);
  return true;
}

/**************** UNDO ***************************/
bool testv2_game_undo() {
  game g = game_default();
  game_play_move(g, 0, 0, S_ONE);   // b 0 0
  game_play_move(g, 0, 0, S_ZERO);  // w 0 0
  game_undo(g);                     //(annulé) b 0 0
  // vérifie que les coups sont bien annulé
  if (game_get_square(g, 0, 0) != S_ONE) {
    game_delete(g);
    return false;
  }
  game_undo(g);
  if (game_get_square(g, 0, 0) != S_EMPTY) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

bool testv2_game_redo() {
  game g = game_default();
  game_play_move(g, 0, 0, S_ONE);   // b 0 0
  game_play_move(g, 0, 0, S_ZERO);  // w 0 0
  game_undo(g);                     //(annulé) b 0 0
  game_undo(g);                     //(annulé) e 0 0
  game_redo(g);                     //(rejoué) b 0 0
  // vérifie que les coups sont bien rejoué
  if (game_get_square(g, 0, 0) != S_ONE) {
    game_delete(g);
    return false;
  }
  game_redo(g);  //(rejoué) w 0 0
  if (game_get_square(g, 0, 0) != S_ZERO) {
    game_delete(g);
    return false;
  }
  // vérifie que game_redo déplace le coup rejoué dans la pile undo
  game_undo(g);  //(annulé) b 0 0
  if (game_get_square(g, 0, 0) != S_ONE) {
    game_delete(g);
    return false;
  }
  game_play_move(g, 0, 0, S_ONE);
  // vérife que l'historique de redo a été effacé après un move
  game_redo(g);
  if (game_get_square(g, 0, 0) != S_ONE) {
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}

/**************** SAVE ***************************/

bool test_game_save() {
  // Sauvegarde avec jeu par défaut
  game gdefault = game_default();
  game_save(gdefault, "default_save.txt");
  game default_save = game_load("default_save.txt");

  // Sauvegarde avec solution du jeu par défaut
  game default_solution = game_default_solution();
  game_save(default_solution, "default_solution_save.txt");
  game default_solution_save = game_load("default_solution_save.txt");

  if (!game_equal(gdefault, default_save) ||
      !game_equal(default_solution, default_solution_save)) {
    game_delete(default_save);
    game_delete(gdefault);
    game_delete(default_solution);
    game_delete(default_solution_save);

    return false;
  }
  game_delete(default_save);
  game_delete(gdefault);
  game_delete(default_solution);
  game_delete(default_solution_save);
  return true;
}

/**************** SOLVE ***************************/

//test le nombre de solution possible pour un jeu
bool test_game_nb_solutions(){
  game g = game_default();
  //test pour game_default
  if (game_nb_solutions(g) != 1){
    game_delete(g);
    return false;
  }
  game_delete(g);
  square s[16] = {
    S_IMMUTABLE_ONE, S_IMMUTABLE_ZERO, S_IMMUTABLE_ZERO, S_EMPTY,
    S_IMMUTABLE_ZERO, S_IMMUTABLE_ONE, S_EMPTY, S_EMPTY,
    S_IMMUTABLE_ONE, S_IMMUTABLE_ONE, S_EMPTY, S_EMPTY,
    S_IMMUTABLE_ZERO, S_IMMUTABLE_ZERO, S_EMPTY, S_EMPTY
  };
  game g1 = game_new_ext(4, 4, s, 0, 0);
  // test avec un jeu 4x4
  if (game_nb_solutions(g1) != 1) {
    game_delete(g1);
    return false;
  }
  game_delete(g1);

  square s1[16] = {
      S_IMMUTABLE_ONE,  S_IMMUTABLE_ZERO, S_IMMUTABLE_ZERO, S_IMMUTABLE_ZERO,
      S_IMMUTABLE_ZERO, S_IMMUTABLE_ONE,  S_EMPTY,          S_EMPTY,
      S_IMMUTABLE_ONE,  S_IMMUTABLE_ONE,  S_EMPTY,          S_EMPTY,
      S_IMMUTABLE_ZERO, S_IMMUTABLE_ZERO, S_EMPTY,          S_EMPTY};
  game g2 = game_new_ext(4, 4, s1, 0, 0);
  // retest avec un autre jeu 4x4
  if (game_nb_solutions(g2) != 0) {
    game_delete(g2);
    return false;
  }
  game_delete(g2);
  return true;
}

//test si un jeu a une solution possible ou non
bool test_game_solve() { 
  game g = game_default();
  //test pour game_default
  if(game_solve(g) != true){
    game_delete(g);
    return false;
  }
  game_delete(g);
  square s[16] = {S_IMMUTABLE_ONE,  S_IMMUTABLE_ZERO, S_IMMUTABLE_ZERO,
                  S_EMPTY,          S_IMMUTABLE_ZERO, S_IMMUTABLE_ONE,
                  S_EMPTY,          S_EMPTY,          S_IMMUTABLE_ONE,
                  S_IMMUTABLE_ONE,  S_EMPTY,          S_EMPTY,
                  S_IMMUTABLE_ZERO, S_IMMUTABLE_ZERO, S_EMPTY,
                  S_EMPTY};
  game g1 = game_new_ext(4, 4, s, 0, 0);
  if (game_solve(g1) != true) {
    game_delete(g1);
    return false;
  }
  game_delete(g1);
  square s1[16] = {
      S_IMMUTABLE_ONE,  S_IMMUTABLE_ZERO, S_IMMUTABLE_ZERO, S_IMMUTABLE_ZERO,
      S_IMMUTABLE_ZERO, S_IMMUTABLE_ONE,  S_EMPTY,          S_EMPTY,
      S_IMMUTABLE_ONE,  S_IMMUTABLE_ONE,  S_EMPTY,          S_EMPTY,
      S_IMMUTABLE_ZERO, S_IMMUTABLE_ZERO, S_EMPTY,          S_EMPTY};
  game g2 = game_new_ext(4, 4, s1, 0, 0);
  //retest avec un autre jeu 4x4
  if (game_nb_solutions(g2) != 0) {
    game_delete(g2);
    return false;
  }
  game_delete(g2);
  return true;
}

/**************** USAGE ***************************/

void usage(int argc, char *argv[]) {
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

/************************************************/

bool test_dummy(char *c) {
  if (c[0] == 'd') {
    if (c[1] == 'u') {
      if (c[2] == 'm') {
        if (c[3] == 'm') {
          if (c[4] == 'y') {
            return true;
          }
        }
      }
    }
  }
  return false;
}

/******************main**************************/

int main(int argc, char *argv[]) {
  if (argc == 1) {
    usage(argc, argv);
  }
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0) {
    ok = test_dummy(argv[1]);
  } else if (strcmp("game_is_empty", argv[1]) == 0) {
    ok = test_game_is_empty();
  } else if (strcmp("game_is_immutable", argv[1]) == 0) {
    ok = test_game_is_immutable();
  } else if (strcmp("game_has_error", argv[1]) == 0) {
    ok = test_game_has_error();
  } else if (strcmp("game_has_error_unique", argv[1]) == 0) {
    ok = testv2_game_has_error_unique();
  } else if (strcmp("game_has_error_wrapping", argv[1]) == 0) {
    ok = testv2_game_has_error_wrapping();
  } else if (strcmp("game_check_move", argv[1]) == 0) {
    ok = test_game_check_move();
  } else if (strcmp("game_get_number", argv[1]) == 0) {
    ok = test_game_get_number();
  } else if (strcmp("game_get_next_number", argv[1]) == 0) {
    ok = test_game_get_next_number();
  } else if (strcmp("game_get_next_number_wrapping", argv[1]) == 0) {
    ok = testv2_game_get_next_number_wrapping();
  } else if (strcmp("game_get_next_square", argv[1]) == 0) {
    ok = test_game_get_next_square();
  } else if (strcmp("game_get_next_square_wrapping", argv[1]) == 0) {
    ok = testv2_game_get_next_square_wrapping();
  } else if (strcmp("game_undo", argv[1]) == 0) {
    ok = testv2_game_undo();
  } else if (strcmp("game_redo", argv[1]) == 0) {
    ok = testv2_game_redo();
  } else if (strcmp("game_save", argv[1]) == 0) {
    ok = test_game_save();
  } else if (strcmp("game_solve", argv[1]) == 0) {
    ok = test_game_solve();
  } else if (strcmp("game_nb_solutions", argv[1]) == 0) {
    ok = test_game_nb_solutions();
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

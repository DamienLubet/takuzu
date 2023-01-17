#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

/***************** TEST DUMMY *********************/
bool test_dummy(void) { return true; }

/******************* TEST GAME_NEW******************************/
bool test_game_new(void) {
  square s[DEFAULT_SIZE * DEFAULT_SIZE] = {
      S_EMPTY,         S_EMPTY,          S_EMPTY, S_ONE,
      S_EMPTY,         S_IMMUTABLE_ZERO, S_EMPTY, S_ONE,
      S_EMPTY,         S_EMPTY,          S_EMPTY, S_EMPTY,
      S_EMPTY,         S_EMPTY,          S_EMPTY, S_IMMUTABLE_ONE,
      S_EMPTY,         S_EMPTY,          S_EMPTY, S_EMPTY,
      S_EMPTY,         S_EMPTY,          S_EMPTY, S_EMPTY,
      S_IMMUTABLE_ONE, S_EMPTY,          S_EMPTY, S_IMMUTABLE_ZERO,
      S_IMMUTABLE_ONE, S_EMPTY,          S_EMPTY, S_IMMUTABLE_ZERO,
      S_EMPTY,         S_EMPTY,          S_EMPTY, S_EMPTY};

// créer un nouveau jeu non vide et comparer avec un jeu vide
  game g = game_new(s);
  if (g == NULL) {
    game_delete(g);
    return false;
  }
  game g2 = game_new_empty();
  if (game_equal(g, g2)) {
    fprintf(stderr, "the squares are all empty !\n");
    game_delete(g2);
    return false;
  }

  game_delete(g);
  game_delete(g2);
  return true;
}
/******************** TEST NEW_EMPTY *************************/

bool test_new_empty(void) {
  game g = game_new_empty();
  if (g == NULL) return false;

//Tester tous les case du jeu pour qu'ils soient tous vides
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      square square = game_get_square(g, i, j);
      if (!(square == S_EMPTY)) {
        fprintf(stderr, "All the squares are not empty !\n");
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}
/************************** TEST game_copy *****************************/

bool test_game_copy(void) {
  game c;
  c = game_default();
  if (c == NULL) return false;

  game g = game_copy(c);
  if (g == NULL) return false;

  //Tester si game_copy marche bien et deux jeux sont identiques
  bool k = game_equal(c, g);
  if (!k) return false;
  if ((game_is_unique(c) != game_is_unique(g)) ||
      (game_is_wrapping(c) != game_is_wrapping(g))) {
    game_delete(g);
    game_delete(c);
    return false;
  }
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

  game m = game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, s, true, true);
  game copy_m = game_copy(m);

  //tester si les options du jeu sont bien copiées
  if (game_is_wrapping(copy_m) != true || game_is_unique(copy_m) != true) {
    return false;
  }
  game_delete(g);S_IMMUTABLE_ONE et S_IMMUTABLE_ZERO 
  game_delete(c);
  game_delete(m);
  game_delete(copy_m);
  return true;
}

/*************************** TEST GAME_EQUAL***************************/

bool test_game_equal(void) {

  game g1 = game_default();
  game g2 = game_default();

//modifier une case pour que les deux jeux ne soitent pas identique
  game_set_square(g1, 0, 1, S_ONE);

//Vérifier les cases des deux jeux et retourner false si ils sont identiques
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_square(g1, i, j) != game_get_square(g2, i, j)) {
        if (game_equal(g1, g2) == true) {
          return false;
        }
      }
    }
  }
  game_delete(g1);
  game_delete(g2);
  return true;
}

/************************* TSET GAME_DELETE ****************************/

bool test_game_delete(void) {
  game g = game_default();
  if (!g) {
    fprintf(stderr, "invalid pointer !\n");
    return false;
  }
  game_delete(g);
  return true;
}
/*************************** TEST SET_SQUARE *******************************/

bool test_set_square(void) {
  game g = game_default();
  if (!g) {
    fprintf(stderr, "invalid pointer in the set square !\n");
    return false;
  }
//Initialiser toutes les cases de tableaux à S_EMPTY
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      game_set_square(g, i, j, S_EMPTY);
    }
  }
  game q = game_new_empty();

  // Tester si set_square a bien initialisé toutes les cases à S_EMPTY
  if (!(game_equal(g, q))) {
    fprintf(stderr, "Error in  the function game_set_square!\n");
    return false;
  }
  game_delete(q);
  //Initialiser des différents  cases avec différents valeurs et puis les tester

  uint k = DEFAULT_SIZE / 2 + 1;
  uint f = DEFAULT_SIZE / 2 - 1;
  game_set_square(g, k, f, S_ONE);
  if (game_get_square(g, k, f) != S_ONE) return false;

  game_set_square(g, f, k, S_IMMUTABLE_ONE);
  if (game_get_square(g, f, k) != S_IMMUTABLE_ONE) return false;

  uint i = DEFAULT_SIZE - 2;
  uint j = DEFAULT_SIZE - 1;

  game_set_square(g, i, j, S_ZERO);
  if (game_get_square(g, i, j) != S_ZERO) return false;

  game_set_square(g, j, i, S_ONE);
  if (game_get_square(g, j, i) != S_ONE) return false;

  uint h = DEFAULT_SIZE - 1;
  game_set_square(g, 0, h, S_ONE);
  if (game_get_square(g, 0, h) != S_ONE) return false;

  game_set_square(g, h, 0, S_ZERO);
  if (game_get_square(g, h, 0) != S_ZERO) return false;

  game_delete(g);
  return true;
}

/**************************** TEST GET_SQUARE ******************************/

bool test_get_square(void) {
  game g = game_new_empty();
  if (!g) {
    fprintf(stderr, "invalid pointer in the get square !\n");
    return false;
  }
  //tester si get_square marche bien avec un jeu tout vide
  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      square square = game_get_square(g, i, j);
      if (square != S_EMPTY) return false;
    }
  }
  // Tester get_square avec différentes valeurs et différents cases du tableaux
  uint k = DEFAULT_SIZE / 2 - 2;
  uint f = DEFAULT_SIZE / 2 - 1;
  game_set_square(g, k, f, S_ONE);
  if (game_get_square(g, k, f) != S_ONE) return false;

  uint i = DEFAULT_SIZE - 1;
  uint j = DEFAULT_SIZE - 2;
  game_set_square(g, i, j, S_IMMUTABLE_ONE);
  if (game_get_square(g, i, j) != S_IMMUTABLE_ONE) return false;

  uint h = DEFAULT_SIZE - 1;
  game_set_square(g, 0, h, S_IMMUTABLE_ZERO);
  if (game_get_square(g, 0, h) != S_IMMUTABLE_ZERO) return false;

  game_set_square(g, h, 0, S_ZERO);
  if (game_get_square(g, h, 0) != S_ZERO) return false;

  game_delete(g);
  return true;
}

/***************** TEST GAME_NEW_EXT  **************************/
bool test_game_new_ext(void) {

  uint nb_cols = 8;
  uint nb_rows = 6;
  square s[nb_cols * nb_rows];

  //initialiser les cases de tableaux avec S_IMMUTABLE_ONE et S_IMMUTABLE_ZERO 
  for (int i = 0; i < nb_cols * nb_rows; i++) {
    if (i % 2 == 0) {
      s[i] = S_IMMUTABLE_ONE;
    } else {
      s[i] = S_IMMUTABLE_ZERO;
    }
  }
  bool wrapping = false;
  bool unique = false;
  //Créer le jeu avec les paramètres souhaitées
  game g = game_new_ext(nb_rows, nb_cols, s, wrapping, unique);
  if (g == NULL) {
    fprintf(stderr, "invalid pointer !\n");
    return false;
  }
  // Tester si toutes les cases de jeu sont initialisées avec S_IMMUTABLE_ONE et S_IMMUTABLE_ZERO 
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      if (game_get_square(g, i, j) == S_ONE ||
          game_get_square(g, i, j) == S_ZERO ||
          game_get_square(g, i, j) == S_EMPTY) {
        return false;
      }
    }
  }
  //Tester les paramètres de jeu si ils sont toutes adaptée 

  if (game_is_wrapping(g) == true) {
    return false;
  }
  if (game_is_unique(g) == true) {
    return false;
  }
  game_delete(g);
  return true;
}
/***************** TEST GAME_NEW_EMPTY_EXT ***********************/
bool test_game_new_empty_ext(void) {

  uint nb_cols = 8;
  uint nb_rows = 6;
  bool wrapping = false;
  bool unique = false;
  
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping, unique);
  if (g == NULL) {
    fprintf(stderr, "invalid pointer !\n");
    return false;
  }
//Vrifiér si toutes les cases du tableau sont vides
  for (uint i = 0; i < nb_rows; i++) {
    for (uint j = 0; j < nb_cols; j++) {
      if (game_get_square(g, i, j) != S_EMPTY) {
        return false;
      }
    }
  }
  //Tester les paramètre s'ils sont bien initialiées
  if (game_is_wrapping(g) != false) {
    return false;
  }
  if (game_is_unique(g) != false) {
    return false;
  }
  game_delete(g);
  return true;
}
/******************** TEST GAME_NB_ROWS ***************************/
bool test_game_nb_rows(void) {

  uint nb_cols = 8;
  uint nb_rows = 6;
  bool wrapping = false;
  bool unique = false;
  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping, unique);

//Créer un nouveau jeu et tester tout simplement le nombre de lignes dans ce jeu
  uint k = game_nb_rows(g);
  if (k != 6) {
    return false;
  }
  game_delete(g);
  return true;
}
/************** USAGE****************/
void usage(int argc, char* argv[]) {
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}
/**********************************************/
int main(int argc, char* argv[]) {
  if (argc != 2) usage(argc, argv);
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0) {
    ok = test_dummy();
  } else if (strcmp("game_new", argv[1]) == 0) {
    ok = test_game_new();
  } else if (strcmp("game_new_empty", argv[1]) == 0) {
    ok = test_new_empty();
  } else if (strcmp("game_copy", argv[1]) == 0) {
    ok = test_game_copy();
  } else if (strcmp("game_equal", argv[1]) == 0) {
    ok = test_game_equal();
  } else if (strcmp("game_delete", argv[1]) == 0) {
    ok = test_game_delete();
  } else if (strcmp("set_square", argv[1]) == 0) {
    ok = test_set_square();
  } else if (strcmp("get_square", argv[1]) == 0) {
    ok = test_get_square();
  } else if (strcmp("game_new_empty_ext", argv[1]) == 0) {
    ok = test_game_new_empty_ext();
  } else if (strcmp("game_new_ext", argv[1]) == 0) {
    ok = test_game_new_ext();
  } else if (strcmp("game_nb_rows", argv[1]) == 0) {
    ok = test_game_nb_rows();
  } else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }
  if (ok){
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  } else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}

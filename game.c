#include "game.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_ext.h"
#include "game_struct.h"

game game_new(square* squares) {
  if (squares == NULL) {
    exit(EXIT_FAILURE);
  }
  // créer un jeu de taille DEFAULT_SIZE*DEFAULT_SIZE avec les options
  // désactivées
  game g = game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, squares, false, false);
  return g;
}

game game_new_empty(void) {
  // créer un jeu vide de taille DEFAULT_SIZE*DEFAULT_SIZE avec les options
  // désactivées
  game g = game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, false, false);
  return g;
}

game game_copy(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  square s[g->rows * g->cols];
  uint k = 0;
  // copie les cases du jeu
  for (uint i = 0; i < g->rows; i++) {
    for (uint j = 0; j < g->cols; j++) {
      s[k] = g->array[i][j];
      k++;
    }
  }
  // créer une copie du jeu avec la taille et les option identiques
  game g_copy = game_new_ext(g->rows, g->cols, s, g->wrapping, g->unique);
  return g_copy;
}

bool game_equal(cgame g1, cgame g2) {
  if (g1 == NULL || g2 == NULL) {
    exit(EXIT_FAILURE);
  }
  // vérifie si les options et la taille du jeu sont identique
  if (g1->rows != g2->rows && g1->cols != g2->rows &&
      g1->unique != g2->unique && g1->wrapping != g2->wrapping) {
    return false;
  }
  // vérifie que les cases des jeux sont identiques
  for (uint i = 0; i < g1->rows; i++) {
    for (uint j = 0; j < g1->cols; j++) {
      if (g1->array[i][j] != g2->array[i][j]) {
        return false;
      }
    }
  }
  return true;
}

// Supprime le jeu
void game_delete(game g) {
  for (uint i = 0; i < g->rows; i++) {
    free(g->array[i]);
  }
  free(g->array);
  queue_free_full(g->q, free);
  queue_free_full(g->p, free);
  free(g);
}

void game_set_square(game g, uint i, uint j, square s) {
  if (g == NULL || i > g->rows || j > g->cols || i < 0 || j < 0) {
    exit(EXIT_FAILURE);
  }
  g->array[i][j] = s;
}

square game_get_square(cgame g, uint i, uint j) {
  if (g == NULL || i > g->rows || j > g->cols || i < 0 || j < 0) {
    exit(EXIT_FAILURE);
  }
  return g->array[i][j];
}

int game_get_number(cgame g, uint i, uint j) {
  if (g == NULL) {
    fprintf(stderr, "invalid pointer!\n");
    exit(EXIT_FAILURE);
  }
  assert(i >= 0 && i < g->rows);
  assert(j >= 0 && j < g->cols);
  square my_square = game_get_square(g, i, j);
  if (my_square == S_IMMUTABLE_ZERO || my_square == S_ZERO) {
    return 0;  // la case contient 0
  } else if (my_square == S_IMMUTABLE_ONE || my_square == S_ONE) {
    return 1;  // la case contient 1
  } else {
    return -1;  // la case est vide
  }
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist) {
  assert(g != NULL);
  square ns;
  // option wrapping activé
  if (g->wrapping == true) {
    if (dir == UP) {
      if (i - dist == -1) {
        return game_get_square(g, g->rows - 1, j);
      } else if (i - dist == -2) {
        return game_get_square(g, g->rows - 2, j);
      }
      ns = game_get_square(g, i - dist, j);
    }
    if (dir == DOWN) {
      if (i + dist == g->rows) {
        return game_get_square(g, 0, j);
      } else if (i + dist == g->rows + 1) {
        return game_get_square(g, 1, j);
      }
      ns = game_get_square(g, i + dist, j);
    }
    if (dir == LEFT) {
      if (j - dist == -1) {
        return game_get_square(g, i, g->cols - 1);
      } else if (j - dist == -2) {
        return game_get_square(g, i, g->cols - 2);
      }
      ns = game_get_square(g, i, j - dist);
    }
    if (dir == RIGHT) {
      if (j + dist == g->cols) {
        return game_get_square(g, i, 0);
      } else if (j + dist == g->cols + 1) {
        return game_get_square(g, i, 1);
      }
      ns = game_get_square(g, i, j + dist);
    }
    // option wrapping désactivé
  } else {
    if (dir == UP) {
      if (i - dist < 0) {
        return -1;
      }
      ns = game_get_square(g, i - dist, j);
    }
    if (dir == DOWN) {
      if (i + dist >= g->rows) {
        return -1;
      }
      ns = game_get_square(g, i + dist, j);
    }

    if (dir == LEFT) {
      if (j - dist < 0) {
        return -1;
      }
      ns = game_get_square(g, i, j - dist);
    }
    if (dir == RIGHT) {
      if (j + dist >= g->cols) {
        return -1;
      }
      ns = game_get_square(g, i, j + dist);
    }
  }
  return ns;
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist) {
  assert(g != NULL);
  square n = game_get_next_square(g, i, j, dir, dist);
  if (n == S_IMMUTABLE_ZERO || n == S_ZERO) {
    return 0;  // la case contient 0
  } else if (n == S_IMMUTABLE_ONE || n == S_ONE) {
    return 1;  // la case contient 1
  } else {
    return -1;  // la case est vide
  }
}

bool game_is_empty(cgame g, uint i, uint j) {
  assert(g != NULL);
  assert(i >= 0 && i < g->rows);
  assert(j >= 0 && j < g->cols);
  return game_get_square(g, i, j) == S_EMPTY;
}

bool game_is_immutable(cgame g, uint i, uint j) {
  assert(g != NULL);
  assert(i >= 0 && i < DEFAULT_SIZE);
  assert(j >= 0 && j < DEFAULT_SIZE);
  square my_square = game_get_square(g, i, j);
  if (my_square == S_IMMUTABLE_ZERO || my_square == S_IMMUTABLE_ONE)
    return true;
  return false;
}

int game_has_error(cgame g, uint i, uint j) {
  assert(g != NULL);
  int n = game_get_number(g, i, j);
  square ns = game_get_square(g, i, j);
  if (ns == S_EMPTY) {  // pas d'erreur si case vide
    return 0;
  }
  uint cols_u, rows_u;
  // has_error avec option unique activé
  if (g->unique == true) {
    // Test si 2 lignes sont identiques
    for (int j1 = 0; j1 < g->cols; j1++) {
      rows_u = 0;
      for (int x = 0; x < g->rows; x++) {
        if (game_get_square(g, x, j) !=
            S_EMPTY) {  // vérifie qu'il n'y a pas de case vide sur la ligne
          if (game_get_number(g, x, j) == game_get_number(g, x, j1) &&
              j != j1) {
            rows_u++;
          }
        }
      }
      if (rows_u == g->rows) {
        return 1;
      }
    }
    // Test si 2 colonnes sont identiques
    for (int i1 = 0; i1 < g->rows; i1++) {
      cols_u = 0;
      for (int x = 0; x < g->cols; x++) {
        if (game_get_square(g, i, x) !=
            S_EMPTY) {  // vérifie qu'il n'y a pas de case vide sur la colonne
          if (game_get_number(g, i, x) == game_get_number(g, i1, x) &&
              i != i1) {
            cols_u++;
          }
        }
      }
      if (cols_u == g->cols) {
        return 1;
      }
    }
  }
  // has_error avec option wrapping
  if (g->wrapping == true) {
    // vérifie que tout 3 squares côte à côte ne soient pas identique
    if (n == game_get_next_number(g, i, j, DOWN, 1) &&
        n == game_get_next_number(g, i, j, DOWN, 2)) {
      return 1;
    }
    if (n == game_get_next_number(g, i, j, UP, 1) &&
        n == game_get_next_number(g, i, j, UP, 2)) {
      return 1;
    }
    if (n == game_get_next_number(g, i, j, RIGHT, 1) &&
        n == game_get_next_number(g, i, j, RIGHT, 2)) {
      return 1;
    }
    if (n == game_get_next_number(g, i, j, LEFT, 1) &&
        n == game_get_next_number(g, i, j, LEFT, 2)) {
      return 1;
    }
    if (n == game_get_next_number(g, i, j, DOWN, 1) &&
        n == game_get_next_number(g, i, j, UP, 1)) {
      return 1;
    }
    if (n == game_get_next_number(g, i, j, LEFT, 1) &&
        n == game_get_next_number(g, i, j, RIGHT, 1)) {
      return 1;
    }
  } else {
    // vérifie que tout 3 squares côte à côte ne soient pas identique
    if (i == 0) {
      if (n == game_get_next_number(g, i, j, DOWN, 1) &&
          n == game_get_next_number(g, i, j, DOWN, 2)) {
        return 1;
      }
    }
    if (i == g->rows - 1) {
      if (n == game_get_next_number(g, i, j, UP, 1) &&
          n == game_get_next_number(g, i, j, UP, 2)) {
        return 1;
      }
    }
    if (j == 0) {
      if (n == game_get_next_number(g, i, j, RIGHT, 1) &&
          n == game_get_next_number(g, i, j, RIGHT, 2)) {
        return 1;
      }
    }
    if (j == g->cols - 1) {
      if (n == game_get_next_number(g, i, j, LEFT, 1) &&
          n == game_get_next_number(g, i, j, LEFT, 2)) {
        return 1;
      }
    }
    if (i > 0 && i < g->rows - 1) {
      if (n == game_get_next_number(g, i, j, DOWN, 1) &&
          n == game_get_next_number(g, i, j, UP, 1)) {
        return 1;
      }
    }
    if (j > 0 && j < g->cols - 1) {
      if (n == game_get_next_number(g, i, j, LEFT, 1) &&
          n == game_get_next_number(g, i, j, RIGHT, 1)) {
        return 1;
      }
    }
  }
  // vérifie qu'il y a autant de 1 que de 0
  int cptj = 0, cpti = 0;
  for (int x = 0; x < g->rows; x++) {
    if (game_get_number(g, x, j) == game_get_number(g, i, j)) {
      cpti++;
    }
  }
  for (int x = 0; x < g->cols; x++) {
    if (game_get_number(g, i, x) == game_get_number(g, i, j)) {
      cptj++;
    }
  }
  if (cptj > g->cols / 2 || cpti > g->rows / 2) {
    return 1;
  }
  return 0;
}

bool game_check_move(cgame g, uint i, uint j, square s) {
  assert(g != NULL);
  if (i < 0 || i >= g->rows || j < 0 || j >= g->cols) {
    return false;
  }
  // on ne peut jouer un immutable
  if (s == S_IMMUTABLE_ONE || s == S_IMMUTABLE_ZERO) {
    return false;
  }
  // on ne peut jouer sur un immutable
  if (game_get_square(g, i, j) == S_IMMUTABLE_ZERO ||
      game_get_square(g, i, j) == S_IMMUTABLE_ONE) {
    return false;
  }
  return true;
}

void game_play_move(game g, uint i, uint j, square s) {
  assert(g != NULL);
  // on ne peut jouer si check_move == false
  if (game_check_move(g, i, j, s) == false) {
    exit(EXIT_FAILURE);
  }
  move data = malloc(sizeof(struct moves));
  if (!data) {
    fprintf(stderr, "Not enough memory!");
    exit(EXIT_FAILURE);
  }
  data->indice_row = i;
  data->indice_col = j;
  data->last_square = g->array[i][j];  // case avant avoir joué
  data->current_square = s;            // case après avoir joué
  // on stocke les donnée dans la pile undo
  queue_push_tail(g->q, data);
  // on vide la pile undo si non vide
  if (queue_is_empty(g->p) == false) {
    queue_clear_full(g->p, free);
  }
  g->array[i][j] = s;
}

bool game_is_over(cgame g) {
  assert(g != NULL);
  // ne doit pas avoir de case vide et d'erreur
  for (int i = 0; i < g->rows; i++) {
    for (int j = 0; j < g->cols; j++) {
      if (game_get_square(g, i, j) == S_EMPTY || game_has_error(g, i, j) != 0) {
        return false;
      }
    }
  }
  return true;
}

void game_restart(game g) {
  assert(g != NULL);
  // les cases S_ONE et S_ZERO deviennent vides
  for (int i = 0; i < g->rows; i++) {
    for (int j = 0; j < g->cols; j++) {
      if (game_get_square(g, i, j) == S_ONE ||
          game_get_square(g, i, j) == S_ZERO) {
        g->array[i][j] = S_EMPTY;
      }
    }
  }
  // vide les piles undo/redo
  queue_clear_full(g->q, free);
  queue_clear_full(g->p, free);
}

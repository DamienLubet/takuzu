#include "game_ext.h"

#include <stdio.h>
#include <stdlib.h>

#include "game_struct.h"

game game_new_ext(uint nb_rows, uint nb_cols, square *squares, bool wrapping,
                  bool unique) {
  if (nb_rows % 2 != 0 || nb_cols % 2 != 0 || squares == NULL) {
    fprintf(stderr, "you must enter un even number for rows and column!\n");
    exit(EXIT_FAILURE);
  }
  struct game_s *g = malloc(sizeof(struct game_s));
  if (g == NULL) {
    fprintf(stderr, "Not enough memory!\n");
    exit(EXIT_FAILURE);
  }
  g->array = malloc(nb_rows * sizeof(square *));
  if (g->array == NULL) {
    fprintf(stderr, "Not enough memory!\n");
    exit(EXIT_FAILURE);
  }
  // initialiser les cases du jeu
  uint k = 0;
  for (uint i = 0; i < nb_rows; i++) {
    g->array[i] = calloc(nb_cols, sizeof(square));
    for (uint j = 0; j < nb_cols; j++) {
      g->array[i][j] = squares[k];
      k++;
    }
  }
  /*Créer la pile pour la fonction undo et redo et initialiser  tous les
   * paramètres*/
  queue *q = queue_new();
  queue *p = queue_new();
  g->rows = nb_rows;
  g->cols = nb_cols;
  g->wrapping = wrapping;
  g->unique = unique;
  g->p = p;
  g->q = q;
  return g;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping,
                        bool unique) {
  square s[nb_cols * nb_rows];
  for (uint i = 0; i < nb_rows * nb_cols; i++) {
    s[i] = S_EMPTY;
  }
  // On appelle game_new_ext et on initialise tous nos paramèteres
  game g = game_new_ext(nb_rows, nb_cols, s, wrapping, unique);
  return g;
}

uint game_nb_rows(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->rows;
}

uint game_nb_cols(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->cols;
}

bool game_is_wrapping(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->wrapping;
}

bool game_is_unique(cgame g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  return g->unique;
}

// annuler les derniers coups joués
void game_undo(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  if (g->q == NULL) {
    exit(EXIT_FAILURE);
  }
  move data;
  // Si la pile est vide la fonction ne fait rien
  if (queue_is_empty(g->q) == true) {
    return;
  } else if (queue_length(g->q) == 1) {
    data = queue_pop_head(g->q);
  } else {
    data = queue_pop_tail(g->q);
  }
  // game_undo déplace le coup annulé dans la pile redo
  if (queue_is_empty(g->p)) {
    queue_push_head(g->p, data);
  } else {
    queue_push_tail(g->p, data);
  }

  g->array[data->indice_row][data->indice_col] = data->last_square;
}

/*game_redo ne déplace pas le coup rejoué dans la pile undo
rejouer les derniers coups annulés*/

// rejouer les derniers coups annulés
void game_redo(game g) {
  if (g == NULL) {
    exit(EXIT_FAILURE);
  }
  if (g->p == NULL) {
    exit(EXIT_FAILURE);
  }
  move data;
  // Si la pile est vide la fonction ne fait rien
  if (queue_is_empty(g->p) == true) {
    return;
  } else if (queue_length(g->p) == 1) {
    data = queue_pop_head(g->p);
  } else {
    data = queue_pop_tail(g->p);
  }
  // game_redo deplace le coup rejoué dans la pile undo
  if (queue_is_empty(g->q)) {
    queue_push_head(g->q, data);
  } else {
    queue_push_tail(g->q, data);
  }
  g->array[data->indice_row][data->indice_col] = data->current_square;
}

#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
#include "game_tools.h"

void usage() {
  fprintf(stderr, "veuillez respectez le syntax suivante :\n");
  fprintf(stderr, "./game_solve <option> <input> [<output>] \n");
  fprintf(stderr, "<option> : -s ou -c \n");
  fprintf(stderr, "<input> : nom du fichier en entrée\n");
  fprintf(stderr, "<output> : nom du fichier en sortie\n");
}

int main(int argc, char *argv[]) {
  if (argc < 3 || argc > 4) {
    usage();
    exit(EXIT_FAILURE);
  }
  game g = NULL;
  char *file = argv[2];  // récoupérer le jeu du fichierinput
  g = game_load(file);

  char *option;  // récoupérer l'option choisi par utilisateur
  if (strcmp("-s", argv[1]) == 0) {
    option = argv[1];
    if (!argv[3]) {
      usage();
      exit(EXIT_FAILURE);
    }

    int len = g->rows * g->cols;
    int word[len];
    unsigned long nbwords = 0;
    if (game_solve(g)) {
      search_solution(g, 0, len, word, &nbwords);
      game_save(g, argv[3]);
    } else {
      fprintf(stderr, "Désolée pas du solution pour ce jeu !\n");
      exit(EXIT_FAILURE);
    }

  } else if (strcmp("-c", argv[1]) == 0) {
    option = argv[1];
    int nb_solution = game_nb_solutions(g);
    game_save(g, argv[3]);

  } else {
    usage();
    exit(EXIT_FAILURE);
  }

  game_delete(g);
  return EXIT_SUCCESS;
}

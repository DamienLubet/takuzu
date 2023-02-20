#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

void usage() {
  fprintf(stderr, "veuillez respectez le syntax suivante :\n");
  fprintf(stderr, "./game_solve <option> <input> [<output>] \n");
  fprintf(stderr, "<option> : -s ou -c \n");
  fprintf(stderr, "<input> : nom du fichier \n");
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

    // A faire

  } else if (strcmp("-c", argv[1]) == 0) {
    option = argv[1];

    // A faire

  } else {
    usage();
    exit(EXIT_FAILURE);
  }

  game_delete(g);
  return EXIT_SUCCESS;
}
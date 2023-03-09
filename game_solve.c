#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
  if (argc < 1 || argc > 4) {
    usage();
    exit(EXIT_FAILURE);
  }
  game g = NULL;
  char *file = argv[2];  // récoupérer le jeu du fichierinput
  g = game_load(file);
  char *option = argv[1];
  if (strcmp(option, "-s") == 0) {
    bool solve = game_solve(g);
    if (!solve) {
      fprintf(stderr, "Désolée pas du solution pour ce jeu !\n");
      exit(EXIT_FAILURE);
    } else {
        if (!argv[3]) {
          printf("Voici la solution du jeu :\n");
          game_print(g);
        } else {
          game_save(g, argv[3]);
        }
      }

    } else if (strcmp(option, "-c") == 0) {
      int nb_solution = game_nb_solutions(g);
      
      if (!argv[3]) {
        printf("Le nombre de solution pour ce jeu est : %d\n", nb_solution);
      }
      FILE *f = fopen(argv[3], "w");
      if (f == NULL) {
        exit(EXIT_FAILURE);
      }
      fprintf(f, "Le nombre de solution pour ce jeu est : %d\n", nb_solution);
      fclose(f);

      } else {
      usage();
      exit(EXIT_FAILURE);
      }

  game_delete(g);
  return EXIT_SUCCESS;
}



  

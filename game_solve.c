#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

void usage() {
  fprintf(stderr, "veuillez respectez le syntax suivante :\n")
      fprintf(stderr, "./game_solve <option> <input> [<output>] \n");
}

int main(int argc, char *argv[]) {
  if (argc < 3) {
    usage();
    exit(EXIT_FAILURE);
  }










}
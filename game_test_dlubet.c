#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"
#include <stdbool.h>
#include <string.h>
#include <assert.h>

void usage(int argc, char *argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

bool test_dummy(char* c){
  if( c[0] == 'd'){
    if( c[1] == 'u'){
      if( c[2] == 'm'){
        if( c[3] == 'm'){
          if( c[4] == 'y'){
            return true;
          }
        }
      }
    }
  }
  return false;
}


int main(int argc, char* argv[]){
  if(argc == 1){
    usage(argc, argv);
  }
  assert(test_dummy(argv[1]) == true);
  return EXIT_SUCCESS;

}


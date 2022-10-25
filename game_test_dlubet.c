#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"
#include <stdbool.h>
#include <string.h>
#include <assert.h>



bool test_is_empty(){
  game g = game_default();
  bool test1 = game_is_empty(g, 0, 0);
  bool test2 = !game_is_empty(g, 0, 1);
  game_delete(g);
  if(test1 && test2){
    return true;
  }
  return false;
}


/****************USAGE***************************/

void usage(int argc, char *argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

/************************************************/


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

/******************main**************************/

int main(int argc, char* argv[]){
  if(argc == 1){
    usage(argc, argv);
  }
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  assert(test_dummy(argv[1]) == true);
  fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
  return EXIT_SUCCESS;

}


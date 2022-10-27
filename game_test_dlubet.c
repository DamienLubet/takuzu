#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"
#include <stdbool.h>
#include <string.h>
#include <assert.h>

game mygame(){
  game g = game_default();
  game_set_square(g, 0, 0, S_ZERO);
  return g;
}

/**************** PLAY_CHECK_MOVE ***************************/

bool test_game_play_check_move(){}

/**************** HAS_ERROR ***************************/

bool test_game_has_error(){}


/**************** IS_IMMUTABLE ***************************/

bool test_game_is_immutable(){
  game g = mygame();
  bool test1 = !game_is_immutable(g, 0, 0);
  bool test2 = game_is_immutable(g, 0, 1);
  if(test1 && test2){
    return true;
  }
  return false;
}


/**************** IS_EMPTY ***************************/

bool test_game_is_empty(){
  game g = game_default();
  bool test1 = game_is_empty(g, 0, 0);
  bool test2 = !game_is_empty(g, 0, 1);
  game_delete(g);
  if(test1 && test2){
    return true;
  }
  return false;
}


/**************** GET_NEXT_NUMBER ***************************/

bool test_game_get_next_number(){
  game g = mygame();
  bool test1;
  bool test2;
  bool test3;

}

/**************** GET_NEXT_SQUARE ***************************/

bool test_game_get_next_square(){
  game g = mygame();

}



/**************** USAGE ***************************/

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
  bool ok = false;
  if (strcmp("dummy", argv[1]) == 0){
    ok = test_dummy(argv[1]);
  }
  else if(strcmp("game_is_empty", argv[1]) == 0){
    ok = test_game_is_empty();
  }
  else if(strcmp("game_is_immutable", argv[1]) == 0){
    ok = test_game_is_immutable();
  }
  else{
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  if(ok){
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }
  else{
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}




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

bool test_game_check_move(){
  game g = mygame();
  bool test;
  bool test2;
  bool test3;
  bool test4;
  bool test5;
  if (game_check_move(g, 0, 0,S_EMPTY) != false && game_check_move(g, 0, 0,S_ONE) != false && game_check_move(g, 0, 0, S_ZERO) != false){
    test = true;
  }
  if (game_check_move(g, 0, 1,S_EMPTY) == false && game_check_move(g, 0, 1,S_ONE) == false && game_check_move(g, 0, 1, S_ZERO) == false){
    test2 = true;
  }
  if (game_check_move(g, 0, 0,S_EMPTY) != false && game_check_move(g, 0, 0,S_IMMUTABLE_ONE) == false && game_check_move(g, 0, 0, S_IMMUTABLE_ZERO) == false){
    test3 = true;
  }
  if(game_check_move(g, 6, 0,S_EMPTY) == false && game_check_move(g, 6, 0,S_ONE) == false && game_check_move(g, 6, 0, S_ZERO) == false){
    test4 = true;
  }
  if(game_check_move(g, 0, 6,S_EMPTY) == false && game_check_move(g, 0, 6,S_ONE) == false && game_check_move(g, 0, 6, S_ZERO) == false){
    test5 = true;
  }
  game_delete(g);
  if(test && test2 && test3 && test4 && test5){
    return true;
  }
  return false;
}

/**************** HAS_ERROR ***************************/

bool test_game_has_error(){
  game g = mygame();
  for (int i = 0; i < DEFAULT_SIZE; i++){
    for (int j = 0; j < DEFAULT_SIZE; j++){
      if(game_has_error(g, i, j) !=0 ){
        return false;
      }
    }
  }
 
  game_set_square(g, 0, 3, S_ZERO);
  game_set_square(g, 0, 4, S_ZERO);
  if(game_has_error(g, 0, 0) == 0 || game_has_error(g, 0, 3) == 0 || game_has_error(g, 0, 4) == 0){
    return false;
  }
  game_set_square(g, 0, 3, S_EMPTY);
  game_set_square(g, 0, 5, S_ZERO);
  if(game_has_error(g, 0, 0) == 0 || game_has_error(g, 0, 3) != 0 || game_has_error(g, 0, 4) == 0 || game_has_error(g, 0, 5) == 0){
    return false;
  }
  game_delete(g);
  return true;
}


/**************** IS_IMMUTABLE ***************************/

bool test_game_is_immutable(){
  game g = game_default();
  bool test;
  bool test2;
  for (int i = 0; i < DEFAULT_SIZE; i++){
    for (int j = 0; j < DEFAULT_SIZE; j++){
      if((i == 0 && j == 1) || (i == 0 && j == 2) || (i == 2 && j == 1) || (i == 2 && j == 4) || 
      (i == 3 && j == 1) || (i == 3 && j == 2) || (i == 4 && j == 2) || (i == 4 && j == 5) || (i == 5 && j == 5)){
        if(game_is_immutable(g,i,j) == true){
          test = true;
        }
      } 
      if(i == 0 && j == 0){
        if(game_is_immutable(g, i, j) == false){
          test2 = true;
        }
      }
    }
  }
  game_delete(g);
  if(test && test2){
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

/**************** GET_NUMBER ***************************/

bool test_game_get_number(){
  game g = game_new_empty();
  if (!g){
    fprintf(stderr,"invalid pointer in the get square !\n") ;
    return false;
  }
  for(uint i = 0; i < DEFAULT_SIZE; i++){
    for (uint j = 0;j < DEFAULT_SIZE; j++){
      square square = game_get_number(g, i, j);
      if(square != -1){
        return false;
      }
    }
  }
  uint k = DEFAULT_SIZE /2;
  uint f = DEFAULT_SIZE /2;
  game_set_square(g, k, f, S_ONE);
  if (game_get_number(g, k, f) != 1){
    return false;
  }
  uint i = DEFAULT_SIZE -1;
  uint j = DEFAULT_SIZE -1;
  game_set_square(g, i, j, S_IMMUTABLE_ONE);
  if (game_get_number( g, i, j) != 1){
    return false;
  } 
  uint h = DEFAULT_SIZE -1;
  game_set_square( g , 0, h, S_IMMUTABLE_ZERO);
  if (game_get_number( g, 0, h) != 0){ 
    return false;
  }
  game_set_square( g ,h ,0,S_ZERO);
  if ( game_get_number( g, h, 0) != 0){
    return false;
  }
  game_delete(g);
  return true ;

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
  else if(strcmp("game_has_error", argv[1]) == 0){
    ok = test_game_has_error();
  }
  else if(strcmp("game_check_move", argv[1]) == 0){
    ok = test_game_check_move();
  }
  else if(strcmp("game_get_number", argv[1]) == 0){
    ok = test_game_get_number();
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




#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <string.h>
#include <assert.h>
#include "game.h"
#include "game_aux.h"




/***************** TEST DUMMY *********************/
bool test_dummy (void){
    return true;
}

/******************* TEST GAME_NEW******************************/
bool test_game_new (void){
  square s[DEFAULT_SIZE * DEFAULT_SIZE] = {S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,
  S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,
  S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY,S_EMPTY};

  
  game g = game_new(s);

  if(g == NULL) return false ;

  if ( g == game_new_empty()){
    fprintf(stderr,"the squares are all empty !\n");
    return false ;
  }
  
  for (int i = 0 ; i < DEFAULT_SIZE ; i++){
    for (int j = 0; j < DEFAULT_SIZE ; j++){
      square square = game_get_square( g, i,  j);
      
      if(square == S_ZERO ||square == S_ONE) {
        fprintf(stderr,"Error in the  initial state of square %d %d \n",i,j);
        return false ;
      }
      
    }
    
  }
  game_delete(g);
  return true ;
}
/******************** TEST NEW_EMPTY *************************/

bool test_new_empty(void){
  game g = game_new_empty();
  if(g == NULL) return false ; ;


  for (int i = 0 ; i < DEFAULT_SIZE ; i++){
    for (int j = 0; j < DEFAULT_SIZE ; j++){
      square square = game_get_square( g, i,  j);
      if (! (square == S_EMPTY)){
        fprintf(stderr,"All the squares are not empty !\n");
        return false;
      }
      
    }
   
 
  }
  game_delete(g);
  return true ;
}
/************************** TEST game_copy *****************************/

bool test_game_copy (void){
  game c ;
  c = game_default();
  if (c == NULL)return false;
 
  game g = game_copy( c );
  if(g == NULL) return false;
  bool k = game_equal( c , g);
  if (!k) return false ;
  game_delete(g);
  game_delete(c);
  return true ;
}

/*************************** TEST GAME_EQUAL***************************/

bool test_game_equal (void){
  game g1 ,g2 ;
  g1 = game_default() ;
  g2 = game_default() ;
  if(g1 == NULL) return false ;
  if(g2 == NULL) return false;
  bool k = game_equal(g1, g2);
  if(k){
    for (int i = 0 ; i < DEFAULT_SIZE ; i++){
      for (int j = 0; j < DEFAULT_SIZE ; j++){
        square square1 = game_get_square( g1, i,  j);
        square square2 = game_get_square( g2, i,  j);
        if (square1 != square2) return false ;

      }
    }
  }
  game_delete(g1);
  game_delete(g2);
  return true ;
}


/************** USAGE****************/
void usage(int argc, char *argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

/**********************************************/

int main(int argc, char *argv[]){
  if (argc != 2)
    usage(argc, argv);

  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]); 

  bool ok = false;
   if (strcmp("dummy", argv[1]) == 0){
    ok = test_dummy();

  }else if (strcmp("game_new", argv[1]) == 0){
    ok = test_game_new();

  }else if (strcmp("game_new_empty", argv[1]) == 0){
    ok = test_new_empty();

  }else if (strcmp("game_copy", argv[1]) == 0){
    ok = test_game_copy();

  }else if (strcmp("game_equal", argv[1]) == 0){
    ok = test_game_equal();


  }else{
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }
if (ok)
  {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }else{
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}



 











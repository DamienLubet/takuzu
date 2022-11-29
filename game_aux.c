#include "game_aux.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include "game.h"



void game_print(cgame g){
    assert(g != NULL);
    printf("   012345\n");
    printf("   ------\n");
    for (uint i = 0 ; i < DEFAULT_SIZE ;i++){
       printf("%d |",i) ;
       for (uint j=0 ; j < DEFAULT_SIZE ; j++){
            switch (game_get_square(g, i,j)){
                case S_EMPTY:
                    printf(" ") ;                           
                    break;
                case S_ZERO:
                    printf("w");
                    break;
                case S_ONE:
                    printf("b");
                    break;
                case S_IMMUTABLE_ZERO:
                    printf("W");
                    break;  
                case S_IMMUTABLE_ONE:
                    printf("B");
                    break;
            }
        }
        printf("|\n"); 
    }
    printf("   ------\n");
    
}

game game_default(void){
    game g;
    assert(g != NULL);
    square s[36] = {S_EMPTY,S_IMMUTABLE_ONE,S_IMMUTABLE_ZERO,S_EMPTY,S_EMPTY,S_EMPTY,
                    S_EMPTY,S_EMPTY ,S_EMPTY ,S_EMPTY ,S_EMPTY,S_EMPTY,
                    S_EMPTY,S_IMMUTABLE_ZERO,S_EMPTY ,S_EMPTY,S_IMMUTABLE_ZERO ,S_EMPTY,
                    S_EMPTY,S_IMMUTABLE_ZERO , S_IMMUTABLE_ONE ,S_EMPTY ,S_EMPTY,S_EMPTY,
                    S_EMPTY,S_EMPTY  ,S_IMMUTABLE_ONE ,S_EMPTY  ,S_EMPTY ,S_IMMUTABLE_ZERO,
                    S_EMPTY,S_EMPTY ,S_EMPTY  ,S_EMPTY ,S_EMPTY,S_IMMUTABLE_ZERO };
   
    
    int k  = 0;
    for (int i = 0; i < DEFAULT_SIZE ;i++){
        for (int j = 0; j < DEFAULT_SIZE ; j++){
            square my_square = s [k];
            game_set_square( g, i, j,my_square );
            k++ ;
        }
    }
    
    return g ;
}

game game_default_solution(void){
    game g ;
    assert(g != NULL);
    square s[36] = {S_ZERO,S_IMMUTABLE_ONE,S_IMMUTABLE_ZERO,S_ONE,S_ZERO,S_ONE,
                    S_ZERO,S_ONE,S_ONE ,S_ZERO ,S_ONE,S_ZERO,
                    S_ONE,S_IMMUTABLE_ZERO,S_ZERO ,S_ONE,S_IMMUTABLE_ZERO ,S_ONE,
                    S_ONE,S_IMMUTABLE_ZERO , S_IMMUTABLE_ONE ,S_ZERO ,S_ZERO,S_ONE,
                    S_ZERO,S_ONE ,S_IMMUTABLE_ONE ,S_ZERO  ,S_ONE ,S_IMMUTABLE_ZERO,
                    S_ONE,S_ZERO ,S_ZERO ,S_ONE ,S_ONE,S_IMMUTABLE_ZERO };
   
    int k  = 0;
    for (int i = 0; i < DEFAULT_SIZE ;i++){
        for (int j = 0; j < DEFAULT_SIZE ; j++){
            square my_square = s [k];
            game_set_square( g, i, j,my_square );
            k++ ;
        }
    }
    
    return g ;
}

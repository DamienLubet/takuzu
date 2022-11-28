#include "game_aux.h"
#include <stdbool.h>

/**  
   012345                       
   ------
0 |wBWbwb|
1 |wbbwbw|
2 |bWwbWb|
3 |bWBwwb|
4 |wbBwbW|
5 |bwwbbW|
   ------
  
   012345
   ------
0 | BW   |
1 |      |                    
2 | W  W |
3 | WB   |
4 |  B  W|
5 |     W|
   ------
*/
/**
 * @brief Prints a game as text on the standard output stream.
 * @details The different squares are respectively displayed as text, as
 * described in @ref index.
 * @param g the game
 * @pre @p g must be a valid pointer toward a game structure.
 **/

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
                    printf("b");#include <stdbool.h>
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

/**
 * @brief Creates the default game.
 * @details See the description of the default game in @ref index.
 * @return the created game
 **/
game game_default(void){
    assert(g != NULL);
    square s[36] = {S_EMPTY,S_IMMUTABLE_ONE,S_IMMUTABLE_ZERO,S_EMPTY,S_EMPTY,S_EMPTY,
                    S_EMPTY,S_EMPTY ,S_EMPTY ,S_EMPTY ,S_EMPTY,S_EMPTY,
                    S_EMPTY,S_IMMUTABLE_ZERO,S_EMPTY ,S_EMPTY,S_IMMUTABLE_ZERO ,S_EMPTY,
                    S_EMPTY,S_IMMUTABLE_ZERO , S_IMMUTABLE_ONE ,S_EMPTY ,S_EMPTY,S_EMPTY,
                    S_EMPTY,S_EMPTY  ,S_IMMUTABLE_ONE ,S_EMPTY  ,S_EMPTY ,S_IMMUTABLE_ZERO,
                    S_EMPTY,S_EMPTY ,S_EMPTY  ,S_EMPTY ,S_EMPTY,S_IMMUTABLE_ZERO };
   
    game g ;
    int k  = 0;
    for (int i = 0; i < DEFAULT_SIZE ;i++){
        for (int j = 0; j < DEFAULT_SIZE ; j++){
        square my_square = s [k];
        game_set_square( g, i, j,my_square );
        k++ ;
        }
    }
    game_print(g);
    return g ;
}


/**
 * @brief Creates the default game solution.
 * @details See the description of the default game in @ref index.
 * @return the created game
 **/
game game_default_solution(void){
    assert(g != NULL);
    square s[36] = {S_ZERO,S_IMMUTABLE_ONE,S_IMMUTABLE_ZERO,S_ONE,S_ZERO,S_ONE,
                    S_ZERO,S_ONE,S_ONE ,S_ZERO ,S_ONE,S_ZERO,
                    S_ONE,S_IMMUTABLE_ZERO,S_ZERO ,S_ONE,S_IMMUTABLE_ZERO ,S_ONE,
                    S_ONE,S_IMMUTABLE_ZERO , S_IMMUTABLE_ONE ,S_ZERO ,S_ZERO,S_ONE,
                    S_ZERO,S_ONE ,S_IMMUTABLE_ONE ,S_ZERO  ,S_ONE ,S_IMMUTABLE_ZERO,
                    S_ONE,S_ZERO ,S_ZERO ,S_ONE ,S_ONE,S_IMMUTABLE_ZERO };
    game g ;
    int k  = 0;
    for (int i = 0; i < DEFAULT_SIZE ;i++){
        for (int j = 0; j < DEFAULT_SIZE ; j++){
        square my_square = s [k];
        game_set_square( g, i, j,my_square );
        k++ ;
        }
    }
    game_print(g);
    return g ;
}

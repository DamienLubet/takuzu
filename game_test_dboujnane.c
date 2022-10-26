#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>

bool test_dummy(char *c){
    if(c[0] == 'd'){
	if(c[1] == 'u'){
		if(c[2] == 'm'){
			if(c[3] == 'm'){
				if(c[4] == 'y'){
					if(c[5] == '\0'){
						return true;
						}
					}
				}
			}
		}
	}
	return false;
}

#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"

void game_play(game g){
    game_set_square(g, 0, 0, S_ZERO);
}

bool test_game_play_move(void){
    game g = game_default();
    if(g == NULL){
        return false;
    }
    game_play(g);
    if(game_is_over(g) == false){
        return true;
    }else{
        return false;
    }
    game_delete(g);
}

bool test_game_is_over(void){
    game g = game_default();
    game g2 = game_default();
    if(g == NULL || g2 == NULL){
        return false;
    }
    game_play(g);
    game_play(g2);
    bool win = game_is_over(g);
    bool win2 = game_is_over(g2);
    if(win == false && win2 == false){
        return true;
    }else{
        return false;
    }
    game_delete(g);
    game_delete(g2);
}

bool test_game_restart(void){
    game g = game_default();
    if(g == NULL){
        return false;
    }
    game_restart(g);
    if(g == NULL){
        game_delete(g);
        return false;
    }else{
        game_delete(g);
        return true;
    }
    game_delete(g);
}

bool test_game_print(void){
    game g = game_default();
    if(g == NULL){
        game_delete(g);
        return false;
    }
    game_print(g);
    return true;
}

bool test_game_default(void){
    game g = game_default();
    if(g == NULL){
        game_delete(g);
        return false;
    }else{
        game_delete(g);
        return true;
    }
}

bool test_game_default_solution(void){
    game g = game_default();
    if(g == NULL){
        return false;
    }
    game_delete(g);
    game solve = game_default_solution();
    if(solve == NULL){
        game_delete(solve);
        return false;
    }else{
        game_delete(solve);
        return true;
    }
}

int main(int argc, char* argv[]){
    if(argc < 2){
        fprintf(stderr, "Invalid parameters\n");
        return EXIT_FAILURE;
    }
    for(int i=1; i<argc; i++){
        if(strcmp(argv[i] ,"test_game_play_move") == 0){
            if(test_game_play_move() == false){
                return EXIT_FAILURE;
            }
        }
        if(strcmp(argv[i] , "test_game_defaulf")== 0){
            if(test_game_default() == false){
                return EXIT_FAILURE;
            }
        }
        if(strcmp(argv[i] , "test_game_default_solution")== 0){
            if(test_game_default_solution() == false){
                return EXIT_FAILURE;
            }
        }
        if(strcmp(argv[i] , "test_game_is_over")== 0){
            if(test_game_is_over() == false){
                return EXIT_FAILURE;
            }
        }
        if(strcmp(argv[i] , "test_game_print")== 0){
            if(test_game_print() == false){
                return EXIT_FAILURE;
            }
        }
        if(strcmp(argv[i] , "test_game_restart")== 0){
            if(test_game_restart() == false){
                return EXIT_FAILURE;
            }
        }
    }
    return EXIT_SUCCESS;
}
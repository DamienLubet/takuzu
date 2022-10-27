#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"

void game_play(game g){
    game_play_move(g, 0, 0, S_ZERO);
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
        game_delete(g);
        game_delete(g2);
        return true;
    }else{
        game_delete(g);
        game_delete(g2);
        return false;
    }
}

bool test_game_restart(void){
    game g = game_default();
    if(g == NULL){
        return false;
    }
    game_play(g);
    game_restart(g);
    if(g == NULL){
        game_delete(g);
        return false;
    }
    square s;
    for(int i=0; i<DEFAULT_SIZE; i++){
        for(int j=0; j<DEFAULT_SIZE; j++){
            s = game_get_square(g, i, j);
            if(s == S_ONE || s == S_ZERO){
                game_delete(g);
                return false;
            }
        }
    }
    game_delete(g);
    return true;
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
    }
    game g1 = game_default();
    for(int i=0;i<DEFAULT_SIZE;i++){
    	for(int j=0; j<DEFAULT_SIZE;j++){
	    if(game_get_square(g, i, j) != game_get_square(g1, i, j)){
	    	return false;
	    }
	}
    }
    if(game_get_square(g, 0, 1) != S_IMMUTABLE_ONE){
    	return false;
    }
    if(game_get_square(g, 0, 2) != S_IMMUTABLE_ZERO){
    	return false;
    }
    if(game_get_square(g, 2, 1) != S_IMMUTABLE_ZERO){
	return false;
    }
    if(game_get_square(g, 2, 4) != S_IMMUTABLE_ZERO){
    	return false;
    }
    if(game_get_square(g, 3, 1) != S_IMMUTABLE_ZERO){
	return false;
    }
    if(game_get_square(g, 3, 2) != S_IMMUTABLE_ONE){
    	return false;
    }
    if(game_get_square(g, 4, 2) != S_IMMUTABLE_ONE){
    	return false;
    }
    if(game_get_square(g, 4, 5) != S_IMMUTABLE_ZERO){
    	return false;
    }
    if(game_get_square(g, 5, 5) != S_IMMUTABLE_ZERO){
	return false;
    }
    game_delete(g);
    return true;
}

bool test_game_default_solution(void){
    game solve = game_default_solution();
	if(solve == NULL){
		game_delete(solve);
		return false;
	}
	square s;
	for(uint i=0; i<DEFAULT_SIZE; i++){
		for(uint j=0; j<DEFAULT_SIZE; j++){
			s = game_get_square(solve, i, j);
			if(s == S_EMPTY){
				game_delete(solve);
				return false;
			}
		}
	}
    game_delete(solve);
    return true;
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

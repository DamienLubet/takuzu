#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"


int main(void){
    game game_g = game_default();
    bool res = game_is_over(game_g);
    char c;
    unsigned int i=0, j=0;
    bool check;
    while(res == false){
        game_print(game_g);
        printf("> ? [h for help]\n");
        scanf(" %c", &c);
        if(c == 'h' || c == 'r' || c == 'q' || c == 'z' || c == 'y'){
            if(c == 'h'){ 
                printf("> action: help\n");
                printf("- press 'w <i> <j>' to put a zero/white at square (i, j)\n");
                printf("- press 'b <i> <j>' to put a one/black at square (i, j)\n");
                printf("- press 'e <i> <j>' to empty square (i, j)\n");
                printf("- press 'r' to restart\n");
                printf("- press 'q' to quit\n");
            }
            if(c == 'r'){ 
                printf("> action: restart\n");
                game_restart(game_g);
            }
            if(c == 'q'){ 
                printf("> action: quit\n");
                printf("What a shame, you gave up !!\n");
                game_delete(game_g);
                return EXIT_SUCCESS;
            }
            if(c == 'z'){
                printf("> action: cancel last move\n");
                game_undo(game_g);
            }
            if(c == 'y'){
                printf("> action: replay last move cancel\n");
                game_redo(game_g);
            }
        }else{
            scanf("%d %d", &i, &j);
                if(c == 'w' || c == 'b' || c == 'e'){
                    if(c == 'w'){
                        check = game_check_move(game_g, i, j, S_ZERO);
                    }
                    if(c == 'b'){
                        check = game_check_move(game_g, i, j, S_ONE);
                    }
                    if(c == 'e'){
                        check = game_check_move(game_g, i, j, S_EMPTY);
                    }
                    if(check == true){
                        if(c == 'w'){
                            printf("> action: play move 'w' into square (%d,%d)\n", i, j);
                            game_play_move(game_g, i, j, S_ZERO);
                        }
                        if(c == 'b'){
                            printf("> action: play move 'b' into square (%d,%d)\n", i, j);
                            game_play_move(game_g, i, j, S_ONE);
                        }
                        if(c == 'e'){
                            printf("> action: play move 'e' into square (%d,%d)\n", i, j);
                            game_play_move(game_g, i, j, S_EMPTY);
                        }
                    }else{ 
                        printf("Error\n");
                    }
                    
            }else{
                printf("Invalid values, check help\n");
            }
            for(int x=0; x<DEFAULT_SIZE; x=x+1){
                for(int y=0; y<DEFAULT_SIZE; y=y+1){
                    if(game_has_error(game_g, x, y) != 0){
                            printf("Error at square (%d, %d)\n", x, y);
                        }
                    }
                }
            }
        res = game_is_over(game_g);
        }
    printf("Congratulations !\n");
    game_print(game_g);
    return EXIT_SUCCESS;
}

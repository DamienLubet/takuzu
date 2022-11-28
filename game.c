#include <stdlib.h>
#include <stdio.h>
#include "game.h"

struct game_s{
    square *s;
};

game game_new(square* squares){
     if(squares == NULL){
          exit(EXIT_FAILURE);
     }
     game g = malloc(sizeof(game));
     if(g == NULL){
          exit(EXIT_FAILURE);
     }
     g->s = malloc((DEFAULT_SIZE*DEFAULT_SIZE)*sizeof(square));
     for(uint i=0; i<DEFAULT_SIZE; i++){
          g->s[i] = squares[i];
     }
    return g;
}

game game_new_empty(void){
     square s[DEFAULT_SIZE*DEFAULT_SIZE] = {S_EMPTY, S_EMPTY, S_EMPTY,S_EMPTY, S_EMPTY, S_EMPTY,S_EMPTY, S_EMPTY, S_EMPTY,S_EMPTY, S_EMPTY, S_EMPTY,S_EMPTY, S_EMPTY, S_EMPTY,
     S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY,S_EMPTY, S_EMPTY, S_EMPTY,S_EMPTY, S_EMPTY, S_EMPTY,S_EMPTY, S_EMPTY, S_EMPTY,S_EMPTY, S_EMPTY,
     S_EMPTY,S_EMPTY, S_EMPTY, S_EMPTY};
     game g = game_new(s);
    return g;
}

game game_copy(cgame g){
     if(g == NULL){
          exit(EXIT_FAILURE);
     }
     game g_copy = game_new(g->s);
     /*
     game g_copy = malloc(sizeof(game));
     g_copy->s = malloc((DEFAULT_SIZE*DEFAULT_SIZE)*sizeof(square));
     for(uint i=0; i<DEFAULT_SIZE*DEFAULT_SIZE; i++){
          g_copy->s[i] = g->s[i];
     }*/
    return g_copy;
}

bool game_equal(cgame g1, cgame g2){
     if(g1 == NULL || g2 == NULL){
          exit(EXIT_FAILURE);
     }
     for(uint i=0; i<DEFAULT_SIZE*DEFAULT_SIZE; i++){
          if(g1->s[i] != g2->s[i]){
               return false;
          }
     }
     return true;
}

void game_delete(game g){
     if(g == NULL){
          exit(EXIT_FAILURE);
     }
     free(g->s);
     free(g);
}

void game_set_square(game g, uint i, uint j, square s){
     if(g == NULL){
          exit(EXIT_FAILURE);
     }
     if(j == 0){
          g->s[i+j] = s;
     }
     if(j == 1){
          g->s[5+i] = s;
     }
     if(j == 2){
          g->s[11+i] = s;
     }
     if(j == 3){
          g->s[17+i] = s;
     }
     if(j == 4){
          g->s[23+i] = s;
     }
     if(j == 5){
          g->s[29+i] = s;
     }
}

square game_get_square(cgame g, uint i, uint j){
     if(g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE || i < 0 || j < 0){
          exit(EXIT_FAILURE);
     }
     if(j == 0){
          return g->s[i+j];
     }else{
          return g->s[(6*j-1)+i];
     }
     /*
     if(j == 1){
          return g->s[5+i];
     }
     if(j == 2){
          return g->s[11+i];
     }
     if(j == 3){
          return g->s[17+i];
     }
     if(j == 4){
          return g->s[23+i];
     }
     if(j == 5){
          return g->s[29+i];
     }*/
}

int game_get_number(cgame g, uint i, uint j){
     /*TO DO*/
    return 0;
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist){
     /*TO DO*/
    return 0;
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist){
     /*TO DO*/
    return 0;
}

bool game_is_empty(cgame g, uint i, uint j){
     /*TO DO*/
    return false;
}

bool game_is_immutable(cgame g, uint i, uint j){
     /*TO DO*/
    return false;
}

int game_has_error(cgame g, uint i, uint j){
     /*TO DO*/
    return 0;
}

bool game_check_move(cgame g, uint i, uint j, square s){
     /*TO DO*/
    return false;
}

void game_play_move(game g, uint i, uint j, square s){
     /*TO DO*/
}

bool game_is_over(cgame g){
     /*TO DO*/
    return false;
}

void game_restart(game g){
     /*TO DO*/
}
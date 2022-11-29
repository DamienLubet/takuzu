#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include "game.h"

struct game_s{
     square* array;
     unsigned int size;
};



game game_new(square* squares){
     if(squares == NULL){
          exit(EXIT_FAILURE);
     }
     game g = malloc(sizeof(game));
     if(g == NULL){
          exit(EXIT_FAILURE);
     }
     g->array = malloc((DEFAULT_SIZE*DEFAULT_SIZE)*sizeof(square));
     for(uint i=0; i<DEFAULT_SIZE; i++){
          g->array[i] = squares[i];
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
     game g_copy = game_new(g->array);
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
          if(g1->array[i] != g2->array[i]){
               return false;
          }
     }
     return true;
}

void game_delete(game g){
     if(g == NULL){
          exit(EXIT_FAILURE);
     }
     free(g->array);
     free(g);
}

void game_set_square(game g, uint i, uint j, square s){
     if(g == NULL){
          exit(EXIT_FAILURE);
     }
     if(j == 0){
          g->array[i+j] = s;
     }
     if(j == 1){
          g->array[5+i] = s;
     }
     if(j == 2){
          g->array[11+i] = s;
     }
     if(j == 3){
          g->array[17+i] = s;
     }
     if(j == 4){
          g->array[23+i] = s;
     }
     if(j == 5){
          g->array[29+i] = s;
     }
}

square game_get_square(cgame g, uint i, uint j){
     if(g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE || i < 0 || j < 0){
          exit(EXIT_FAILURE);
     }
     if(j == 0){
          return g->array[i+j];
     }else{
          return g->array[(6*j-1)+i];
     }
     /*
     if(j == 1){
          return g->s[5+i];
     }=======



>>>>>>> 745a2f23c8b78f612b8eee44fefd7f242aa9641a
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
    if(g== NULL){
        fprintf(stderr,"invalid pointer!\n"); make: failure
        exit(EXIT_FAILURE);
    }
    assert (i>= 0 && i < g->size);
    assert (j >= 0 && j < g->size);
    square my_square = game_get_square( g, i, j) ;
    if(my_square == S_IMMUTABLE_ZERO ||my_square == S_ZERO){
        return 0 ;
    }
    else if(my_square == S_IMMUTABLE_ONE ||my_square == S_ONE){
        return 1 ;
    }else{
        return -1;
    }
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist){
    /*TO DO*/
    assert(g != NULL);
    square ns;
    if( dir == UP){
        ns = game_get_square(g, i-dist, j);
        if(i-dist < 0){
           return -1;
        }
    }
    if( dir == DOWN){
        ns = game_get_square(g, i+dist, j);
        if(i-dist > g->size){
            return -1;
        }
        return ns;
    }
    if( dir == LEFT){
        ns = game_get_square(g, i, j-dist);
        if(-dist < 0){
            return -1;
        }

    }
    if( dir == RIGHT){
        ns = game_get_square(g, i, j+dist);
        if(-dist < g->size){
            return -1;
        }
    }
    return ns;
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist){
     /*TO DO*/
    assert(g != NULL);
    int n;
    if( dir == UP){
        n = game_get_square(g, i-dist, j);
        if(i-dist < 0){
            return -1;
        }
    }
    if( dir == DOWN){
        n = game_get_square(g, i+dist, j);
        if(i-dist > g->size){
            return -1;
        }
     }
    if( dir == LEFT){
        n = game_get_square(g, i, j-dist);
        if(-dist < 0){
            return -1;
        }

    }
    if( dir == RIGHT){
        n = game_get_square(g, i, j+dist);
        if(-dist < g->size){
            return -1;
        }
    }
    return n;
}



bool game_is_empty(cgame g, uint i, uint j){
    assert(g != NULL);
    assert (i>= 0 && i < g->size);
    assert (j >= 0 && j < g->size);
    return game_get_square( g, i, j) == S_EMPTY ;
}

bool game_is_immutable(cgame g, uint i, uint j){
    assert(g != NULL);
    assert (i>= 0 && i < DEFAULT_SIZE);
    assert (j >= 0 && j < DEFAULT_SIZE);
    square my_square = game_get_square( g, i, j) ;
    if (my_square == S_IMMUTABLE_ZERO ||my_square == S_IMMUTABLE_ONE)
        return true ;
    return false ;
}

int game_has_error(cgame g, uint i, uint j){
    /*TO DO*/
    assert(g != NULL);
    if(game_get_number(g, i, j) == game_get_next_number(g, i, j, UP, 1) && game_get_number(g, i, j) == game_get_next_number(g, i, j, UP, 2)){
          return 1;
    }
    if(game_get_number(g, i, j) == game_get_next_number(g, i, j, DOWN, 1) && game_get_number(g, i, j) == game_get_next_number(g, i, j, DOWN, 2)){
        return 1;
    }
    if(game_get_number(g, i, j) == game_get_next_number(g, i, j, LEFT, 1) && game_get_number(g, i, j) == game_get_next_number(g, i, j, LEFT, 2)){
        return 1;
    }
    if(game_get_number(g, i, j) == game_get_next_number(g, i, j, RIGHT, 1) && game_get_number(g, i, j) == game_get_next_number(g, i, j, RIGHT, 2)){
        return 1;
    }
    int cptj = 0, cpti = 0;
    for(int x = 0; x < g->size; x++){
        if(game_get_number(g, x, j) == game_get_number(g, i, j)){
            cptj++;
        }
        if(game_get_number(g, i, x) == game_get_number(g, i, j)){
            cpti++;
        }
    }
    if(cptj > 3 || cpti > 3){
        return 1;
    }
    return 0;
}

bool game_check_move(cgame g, uint i, uint j, square s){
    /*TO DO*/
    assert(g != NULL);
    if(i < 0 || i > g->size || j < 0 || j > g->size){
        return false;
    }
    if(s == S_IMMUTABLE_ONE || s == S_IMMUTABLE_ZERO){
        return false;
    }
    if(game_get_square(g, i, j) == S_IMMUTABLE_ZERO || game_get_square(g, i, j) == S_IMMUTABLE_ONE){
        return false;
    }
    return true;
}

void game_play_move(game g, uint i, uint j, square s){
     /*TO DO*/
    assert(g != NULL);
    if(game_check_move(g, i, j, s) == false){
        exit(EXIT_FAILURE);
    }
    g->array[i+j] = s;
}

bool game_is_over(cgame g){
    /*TO DO*/
    assert(g != NULL);
    for (int i = 0; i < g->size; i++){
        for(int j = 0; j < g->size; j++){
            if(game_get_square(g, i, j) == S_EMPTY){
                return false;
            }
            if(game_has_error(g, i, j) != 0){
                return false;
            }
        }
    }
    return true;
}

void game_restart(game g){
    /*TO DO*/
    assert(g != NULL);
    for(int i = 0; i < g->size; i++){
        for(int j = 0; j < g->size; j++){
            if(game_get_square(g, i, j) == S_ONE || game_get_square(g, i, j) == S_ZERO){
                g->array[i+j] = S_EMPTY;
            }
        }
    }
}
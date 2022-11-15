#include <stdlib.h>
#include <stdio.h>
#include "game.h"
#include "game_aux.h"
#include "game_aux.c"

struct game_s{
    
    square* array ;

};


game game_new(square* squares){
     /*TO DO*/
    return 0;
}


game game_new_empty(void){
     /*TO DO*/
    return 0;
}

game game_copy(cgame g){
     /*TO DO*/
    return g;
}

bool game_equal(cgame g1, cgame g2){
     /*TO DO*/
}

void game_delete(game g){
     /*TO DO*/
}

void game_set_square(game g, uint i, uint j, square s){
     /*TO DO*/
}

square game_get_square(cgame g, uint i, uint j){
     /*TO DO*/
    return S_ONE;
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
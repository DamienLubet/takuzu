#include "game_ext.h"
#include <stdio.h>
#include <stdlib.h>

struct game_s{
    square ** array;
    uint size;
    uint rows;
    uint cols;
    bool wrapping;
    bool unique;
}

game game_new_ext(uint nb_rows, uint nb_cols, square* squares, bool wrapping, bool unique) { return 0; }

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping, bool unique) { return 0; }

uint game_nb_rows(cgame g) { return 0; }

uint game_nb_cols(cgame g){
    if(g == NULL){
        exit(EXIT_FAILURE);
    }
    return g->cols;
    }

bool game_is_wrapping(cgame g){
    if(g == NULL){
        exit(EXIT_FAILURE);
    }
    return g->wrapping;
}

bool game_is_unique(cgame g){
    if(g == NULL){
        exit(EXIT_FAILURE);
    }/*
    bool unique = true;
    uint i_p = 0;
    sur les lignes
    while(i_p != g->cols){
        for(uint i=0; i<g->cols; i++){
            if(i_p == i){
                i = i + 1;
            }
            for(uint j=0; j<g->rows; j++){
                if(g->array[i_p][j] == g->array[i][j]){
                    unique = false;
                }
            }
        }
    }
    sur les colonnes
    uint i_p = 0;
    while(i_p != g->rows){
        for(uint i=0; i<g->rows; i++){
            if(i_p == i){
                i = i + 1;
            }
            for(uint j=0; j<g->cols; j++){
                if(g->array[j][i_p] == g->array[j][i]){
                    unique = false;
                }
            }
        }
    }
    return unique;*/
    return g->unique;
    }

void game_undo(game g) {}

void game_redo(game g) {}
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
};

game game_new_ext(uint nb_rows, uint nb_cols, square* squares, bool wrapping, bool unique) { 
    if(nb_rows % 2 != 0 || nb_cols % 2 != 0){
        fprintf(stderr,"you must enter un even number for ligne and column!\n");
        exit(EXIT_FAILURE);
    }
    if(squares == NULL){
        fprintf(stderr,"invalid squares pointer !\n");
    }  
    struct game_s* g = malloc (sizeof(struct game_s));
    if (g == NULL){
        fprintf(stderr,"Not enough memory!\n");
        exit(EXIT_FAILURE);
    }
    g->array = malloc (nb_rows * sizeof(square*));
    if (g->array == NULL){
        fprintf(stderr,"Not enough memory!\n");
        exit(EXIT_FAILURE);
    }
    uint k = 0 ;
    for( uint i = 0 ; i < nb_rows ; i++){
        g->array[i] = calloc (nb_cols,sizeof(square));
        for (uint j = 0 ; j < nb_cols ; j++){
            g-> array[i][j] = squares[k];
            k++;
        }
    }
    g->rows = nb_rows;
    g->cols = nb_cols;
    g-> size = nb_cols * nb_rows ;
    g-> wrapping = wrapping ;
    g-> unique = unique ;
    return g; 
}


game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping, bool unique) {
    if(nb_rows % 2 != 0 || nb_cols % 2 != 0){
        fprintf(stderr,"you must enter un even number for ligne and column!\n");
        exit(EXIT_FAILURE);
    }
    square s [nb_cols * nb_rows];
    for(uint i = 0 ; i< nb_rows *nb_cols ; i++){

         s[i] = S_EMPTY;
    }
    game g = game_new_ext(nb_rows, nb_cols, s , wrapping, unique);
    return g ;
}

uint game_nb_rows(cgame g) { 
    if(g == NULL){
        exit(EXIT_FAILURE);
    }
    return g->rows ;  
}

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
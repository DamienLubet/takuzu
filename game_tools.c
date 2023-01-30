#include "game_tools.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game.h"
#include "game_struct.h"

#include <stdio.h>
#include <stdlib.h>


game game_load(char *filename){
    FILE *f = fopen(filename, "w");
    if(f == NULL){
        exit(EXIT_FAILURE);
    }
    uint nb_rows, nb_cols, wrapping_int, unique_int;
    fscanf(f, "%u %u %u %u\n", nb_rows, nb_cols, wrapping_int, unique_int);
    /*initialisation de wrapping et unique*/
    if(wrapping_int == 0){
        bool wrapping = false;
    }else{
        bool wrapping = true;
    }
    if(unique_int == 0){
        bool unique = false;
    }else{
        bool unique = true;
    }
    /*initialisation de la grille du jeu*/
    char c;
    square s[nb_rows*nb_cols];
    for(uint i=0; i<nb_rows*nb_cols; i++){
        fscanf(f, "%s", c);
        if(c == 'e'){
            s[i] = S_EMPTY;
        }
        if(c == 'w'){
            s[i] = S_ZERO;
        }
        if(c == 'b'){
            s[i] = S_ONE;
        }
        if(c == 'W'){
            s[i] = S_IMMUTABLE_ZERO;
        }
        if(c == 'B'){
            s[i] = S_IMMUTABLE_ONE;
        }
    }
    /*initialise le jeu*/
    game g = game_new_ext(nb_rows, nb_cols, s, wrapping, unique);
    return g;
}

void game_save(cgame g, char *filename){
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        exit(EXIT_FAILURE);
    }
    int wrapping = (int) g->wrapping;
    int unique = (int) g->unique;
    fprintf(f, "%d %d %d %d\n", g->rows, g->cols, wrapping, unique);
    for(int i = 0; i < g->rows; i++){
        for(int j = 0; j < g-> cols; j++){
            square square = game_get_square(g, i, j);
            if (square == S_EMPTY){
                fprintf(f, "e");
            }
            if (square == S_ONE){
                fprintf(f, "b");
            }
            if (square == S_ZERO){
                fprintf(f, "w");
            }
            if (square == S_IMMUTABLE_ONE) {
                fprintf(f, "B");
            }
            if (square == S_IMMUTABLE_ZERO) {
                fprintf(f, "W");
            }
        }
        fprintf(f, "\n");
    }
    fclose(f);
}

void game_save(cgame g, char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        exit(EXIT_FAILURE);
    }
    int wrapping = (int)g->wrapping;
    int unique = (int)g->unique;
    fprintf(f, "%d %d %d %d\n", g->rows, g->cols, wrapping, unique);
    for (int i = 0; i < g->rows; i++) {
        for (int j = 0; j < g->cols; j++) {
            square square = game_get_square(g, i, j);
            if (square == S_EMPTY) {
                fprintf(f, "e");
            }
            if (square == S_ONE) {
                fprintf(f, "b");
            }
            if (square == S_ZERO) {
                fprintf(f, "w");
            }
            if (square == S_IMMUTABLE_ONE) {
                fprintf(f, "B");
            }
            if (square == S_IMMUTABLE_ZERO) {
                fprintf(f, "W");
            }
        }
        fprintf(f, "\n");
    }
    fclose(f);
}
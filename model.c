// SDL2 Demo by aurelien.esnard@u-bordeaux.f
#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

/* **************************************************************** */

#define FONT "res/arial.ttf"
#define BACKGROUND "res/background.png"
#define GRILLE "res/grille.png"
#define FONTSIZE 20
#define IMMUTABLE_ONE "res/immutable_one.png"
#define IMMUTABLE_ZERO "res/immutable_zero.png"
#define ZERO "res/zero.png"
#define ONE "res/one.png"

/* **************************************************************** */

struct Env_t {
  SDL_Texture *background;
  game g;
  SDL_Texture *grille;
  SDL_Texture *text;
  SDL_Texture *zero;
  SDL_Texture *one;
  SDL_Texture *immutable_zero;
  SDL_Texture *immutable_one;
};

/* **************************************************************** */

char* help_message(){
  char* help = "- press 'w <i> <j>' to put a zero/white at square (i, j)\n"
                  "- press 'b <i> <j>' to put a one/black at square (i, j)\n"
                  "- press 'e <i> <j>' to empty square (i, j)\n"
                  "- press 'r' to restart\n"
                  "- press 'q' to quit\n"
                  "- press 'z' to cancel last move\n"
                  "- press 'y' to replay last move cancel\n"
                  "- press 's <filename>' to save current game state";
  return help;
}

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));

  /* get current window size */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

  /* init text texture using Arial font */
  SDL_Color color = {0, 0, 0, 0}; /* blue color in RGBA */
  TTF_Font *font = TTF_OpenFont(FONT, FONTSIZE);

  if (!font) ERROR("TTF_OpenFont: %s\n", FONT);
  TTF_SetFontStyle(font,
                   TTF_STYLE_BOLD);  // TTF_STYLE_ITALIC | TTF_STYLE_NORMAL
  SDL_Surface *surf =
  TTF_RenderText_Blended(font, "> Press [h for help]",
                             color);  // blended rendering for ultra nice text
  env->text = SDL_CreateTextureFromSurface(ren, surf);
  SDL_FreeSurface(surf);
  TTF_CloseFont(font);

  if(argc == 2){
    env->g = game_load(argv[1]);
  }else{
  env->g = game_default();}

  /* init bomb texture from PNG image */
  env->zero = IMG_LoadTexture(ren, ZERO);
  if (!env->zero) ERROR("IMG_LoadTexture: %s\n", ZERO);

  env->one = IMG_LoadTexture(ren, ONE);
  if (!env->one) ERROR("IMG_LoadTexture: %s\n", ONE);
  env->immutable_zero = IMG_LoadTexture(ren, IMMUTABLE_ZERO);
  if (!env->immutable_zero) ERROR("IMG_LoadTexture: %s\n", IMMUTABLE_ZERO);

  env->immutable_one = IMG_LoadTexture(ren, IMMUTABLE_ONE);
  if (!env->immutable_one) ERROR("IMG_LoadTexture: %s\n", IMMUTABLE_ONE);

  env->grille = IMG_LoadTexture(ren, GRILLE);
  if (!env->immutable_one) ERROR("IMG_LoadTexture: %s\n", GRILLE);

  return env;
}
/* **************************************************************** */
/* PUT YOUR CODE HEmodel.c game.c game_aux.c game_ext.c queue.c game_tools.c
 * RE TO RENDER TEXTURES, ... */

void render(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  SDL_Rect rect;

  /* get current window size */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* render background texture */
  SDL_RenderCopy(ren, env->background, NULL, NULL); /* stretch it */

  /* render text texture */
  SDL_QueryTexture(env->text, NULL, NULL, &rect.w, &rect.h);
  rect.x = w / 2 - rect.w / 2;
  rect.y = h / 34;
  SDL_RenderCopy(ren, env->text, NULL, &rect);

  /* render rectangle border merge texture */
  SDL_Rect rect5;
  SDL_QueryTexture(env->grille, NULL, NULL, &rect5.w, &rect5.h);

  rect5.x = w / 10 +1;
  rect5.y = h / 8+1;
  rect5.w = w - 2 * (w / 10);
  rect5.h = h - 2 * (h / 8);
  SDL_RenderCopy(ren, env->grille, NULL, &rect5);

  /* render rectangle border game texture */
  const int merge_width = (w / 10);
  const int merge_height =(h / 8);
  const int game_width = w - 2 * merge_width;
  const int game_height = h - 2 * merge_height;
  const int cord_x = w / 10 ;
  const int cord_y = h / 8 ;

  SDL_Rect rect1;
  rect1.x = cord_x;
  rect1.y = cord_y;
  rect1.w = game_width ;
  rect1.h = game_height ;

/*
  SDL_SetRenderDrawColor(ren, 0, 0, 0, SDL_ALPHA_OPAQUE);
  SDL_RenderDrawRect(ren, &rect1);*/

  /* render lines */
  int c;
  for (int i = 0; i < game_nb_cols(env->g); i++) {
    SDL_Rect rect2;

    c = (rect1.w / game_nb_cols(env->g));
    int j = i * c;
    rect2.x = cord_x + j;
    rect2.y = cord_y;
    rect2.w = (w - 2 * cord_x) / game_nb_cols(env->g);
    rect2.h = h - 2 * cord_y;

    SDL_SetRenderDrawColor(ren, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderDrawRect(ren, &rect2);
  }

  /* render cols */
  int k;
  for (int i = 0; i < game_nb_rows(env->g); i++) {
    SDL_Rect rect3;

    k = (rect1.h / game_nb_rows(env->g));
    int j = i * k;
    rect3.x = cord_x;
    rect3.y = cord_y + j;
    rect3.w = (w - 2 * cord_x);
    rect3.h = (h - 2 * cord_y) / game_nb_rows(env->g);
    SDL_SetRenderDrawColor(ren, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderDrawRect(ren, &rect3);
  }

  /* render jeu texture */
  SDL_Rect rect4;
  rect4.x = cord_x;
  rect4.y = cord_y;
  int width_case = (game_width / game_nb_cols(env->g));
  int height_case = (game_height/ game_nb_rows(env->g));

  for (int i = 0; i < game_nb_cols(env->g); i++) {
    for (int j = 0; j < game_nb_rows(env->g); j++) {
      rect4.x = (cord_x + (j * width_case));
      rect4.y = (cord_y + (i * height_case));
    
      SDL_Rect rect5;
      rect5.x = (cord_x + (j * width_case));
      rect5.y = (cord_y + (i * height_case));
      rect5.w = ((rect1.w) / game_nb_cols(env->g));
      rect5.h = ((rect1.h) / game_nb_rows(env->g));


      SDL_Rect error;
      error.x = rect5.x ;
      error.y = rect5.y ;
      error.h = rect5.h ;
      error.w = rect5.w ;

      if (game_get_square(env->g, i, j) == S_ONE) {
        SDL_QueryTexture(env->one, NULL, NULL, &rect4.w, &rect4.h);
        SDL_RenderCopy(ren, env->one, NULL, &rect5);
      } else if (game_get_square(env->g, i, j) == S_ZERO) {
        SDL_QueryTexture(env->zero, NULL, NULL, &rect4.w, &rect4.h);
        SDL_RenderCopy(ren, env->zero, NULL, &rect5);
      } else if (game_get_square(env->g, i, j) == S_IMMUTABLE_ONE) {
        SDL_QueryTexture(env->immutable_one, NULL, NULL, &rect4.w, &rect4.h);
        SDL_RenderCopy(ren, env->immutable_one, NULL, &rect5);
      } else if (game_get_square(env->g, i, j) == S_IMMUTABLE_ZERO) {
        SDL_QueryTexture(env->immutable_zero, NULL, NULL, &rect4.w, &rect4.h);
        SDL_RenderCopy(ren, env->immutable_zero, NULL, &rect5);
      } 
      
      if(game_has_error(env->g, i, j) != 0 ){
          SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
          SDL_SetRenderDrawColor(ren, 255, 0, 0, 60); // Rouge
          // Dessin du rectangle rempli avec la couleur de fond
          SDL_RenderFillRect(ren, &error);
      }
      
    }
  }

}
/*************************************************************************/



/* PUT YOUR CODE HERE TO PROCESS EVENTS */
bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e) {
  int w, h;

  if (e->type == SDL_QUIT) {
    return true;
  }
  if(game_is_over(env->g) == true){
      /* init text texture using Arial font */
    SDL_Color color = {0, 0, 255, 0}; /* blue color in RGBA */
    TTF_Font *font = TTF_OpenFont(FONT, FONTSIZE);

    if (!font) ERROR("TTF_OpenFont: %s\n", FONT);
    TTF_SetFontStyle(font,
                    TTF_STYLE_BOLD);  // TTF_STYLE_ITALIC | TTF_STYLE_NORMAL
    SDL_Surface *surf =
    TTF_RenderText_Blended(font, "VICTORY!",
                              color);  // blended rendering for ultra nice text
    env->text = SDL_CreateTextureFromSurface(ren, surf);
    SDL_FreeSurface(surf);
    TTF_CloseFont(font);
    if (e->type == SDL_KEYDOWN) {
      switch (e->key.keysym.sym) {
        case SDLK_r:
          game_restart(env->g);
          break;
        case SDLK_ESCAPE:
          return true;
          break;
      } 
    }
    return false;
  }
  SDL_GetWindowSize(win, &w, &h);
  const int merge_width = (w / 10);
  const int merge_height =(h / 8);
  const int game_width = w - 2 * merge_width;
  const int game_height = h - 2 * merge_height;
  const int cord_x = w / 10 ;
  const int cord_y = h / 8 ;
  int width_case = (game_width / game_nb_cols(env->g));
  int height_case = (game_height/ game_nb_rows(env->g));

  
  /* Android events */
#ifdef __ANDROID__
  if (e->type == SDL_FINGERDOWN) {
    //env->mario_x = e->tfinger.x * w; /* tfinger.x, normalized in [0..1] */
    //env->mario_y = e->tfinger.y * h; /* tfinger.y, normalized in [0..1] */
  }
  /* other events */
#else

  if ( e->type == SDL_MOUSEBUTTONDOWN){
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);

    int x = mouse.x;
    int y = mouse.y;

    for (int i = 0; i < game_nb_cols(env->g);i++){
      int x1 = (cord_x + (i * width_case));
      int x2 = (cord_x + ((i+1) * width_case));
        
          
      if ((x > x1)&&(x < x2)){
        for (int j = 0; j < game_nb_rows(env->g);j++){
          int y1 = (cord_y + (j * height_case));
          int y2 = (cord_y + ((j +1) * height_case));
          if ((y > y1)&&(y < y2)){
            if (game_get_square(env->g , j, i) == S_EMPTY){
              game_play_move(env->g , j, i, S_ZERO);
            }else if (game_get_square(env->g , j, i) == S_ZERO){
              game_play_move(env->g , j, i, S_ONE);
            }else if (game_get_square(env->g, j, i) == S_ONE){
              game_play_move(env->g , j, i, S_EMPTY);
            }
            else {
              return false;
            }

          }
        }
      }
    }
  }else if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
      case SDLK_h:
        // affiche une fenêtre pop-up contenant les messages d'aide
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Help", help_message(), NULL);
        break;
      case SDLK_y:
        game_redo(env->g);
        break;
      case SDLK_z:
        game_undo(env->g);
        break;
      case SDLK_r:
        game_restart(env->g);
        break;
      case SDLK_s:
        game_solve(env->g);
        break;
      case SDLK_ESCAPE:
        return true;
        break;
    }
  }
  
  #endif
 return false; 
}

/* **************************************************************** */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  /* PUT YOUR CODE HERE TO CLEAN MEMORY */
  SDL_DestroyTexture(env->background);
  SDL_DestroyTexture(env->text);
  SDL_DestroyTexture(env->zero);
  SDL_DestroyTexture(env->one);
  SDL_DestroyTexture(env->immutable_one);
  SDL_DestroyTexture(env->immutable_zero);
  game_delete(env->g);
  free(env);
}

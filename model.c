// SDL2 Demo by aurelien.esnard@u-bordeaux.fr

#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* **************************************************************** */

#define BACKGROUND "background.png"
#define FONT "arial.ttf"
#define FONTSIZE 20
#define S_IMMUTABLE_ONE "2.png"
#define S_IMMUTABLE_ZERO "4.png"
#define S_ZERO "3.png"
#define S_ONE "1.png"

/* **************************************************************** */

struct Env_t {
  SDL_Texture *background;
  SDL_Texture *g;
  SDL_Texture *text;
  SDL_Texture *empty;
  SDL_Texture *zero;
  SDL_Texture *one;
  SDL_Texture *immutable_zero;
  SDL_Texture *immutable_one;

  int g_x, g_y;
  int zero_x, zero_y;
  int one_x, one_y;
  int immutable_one_x, immutable_one_y;
  int immutable_zero_x, immutable_zero_y;
};

/* **************************************************************** */

Env *init(SDL_Window *win, SDL_Renderer *ren, int argc, char *argv[]) {
  Env *env = malloc(sizeof(struct Env_t));

  /* get current window size */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* init positions */
  env->g_x = w / 10;
  env->g_y = h / 8;

  /*init background*/
  env->background = IMG_LoadTexture(ren, BACKGROUND);
  if (!env->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

  /* init text texture using Arial font */
  SDL_Color color = {0, 0, 0, 0}; /* blue color in RGBA */
  TTF_Font *font = TTF_OpenFont(FONT, FONTSIZE);
  if (!font) ERROR("TTF_OpenFont: %s\n", FONT);
  TTF_SetFontStyle(font,
                   TTF_STYLE_BOLD);  // TTF_STYLE_ITALIC | TTF_STYLE_NORMAL
  SDL_Surface *surf =
      TTF_RenderText_Blended(font, "Bienvenue au jeu Takuzu!",
                             color);  // blended rendering for ultra nice text
  env->text = SDL_CreateTextureFromSurface(ren, surf);
  SDL_FreeSurface(surf);
  TTF_CloseFont(font);

  /*init game*/
  if (argc != 2) {
    env->g = game_default();
  }
  env->g = game_load(argv[1]);

  /*init texture for square*/
  env->one = IMG_LoadTexture(ren, S_ONE);
  env->zero = IMG_LoadTexture(ren, S_ZERO);
  env->immutable_zero = IMG_LoadTexture(ren, S_IMMUTABLE_ZERO);
  env->immutable_one = IMG_LoadTexture(ren, S_IMMUTABLE_ONE);
  return env;
}
/* **************************************************************** */
/* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */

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

  /* render rectangle border texture */
  SDL_Rect rect5;
  rect5.x = w / 11 - 20;
  rect5.y = h / 9 - 20;
  rect5.w = w - 2 * (w / 11 - 20);
  rect5.h = h - 2 * (h / 9 - 20);
  SDL_SetRenderDrawColor(ren, 0xA0, 0xA0, 0xA0, SDL_ALPHA_OPAQUE);
  SDL_RenderFillRect(ren, &rect5);

  /* render rectangle border Principale texture */
  SDL_Rect rect1;
  rect1.x = w / 10;
  rect1.y = h / 8;
  rect1.w = w - 2 * (w / 10);
  rect1.h = h - 2 * (h / 8);
  SDL_SetRenderDrawColor(ren, 0, 0, 0, SDL_ALPHA_OPAQUE);
  SDL_RenderDrawRect(ren, &rect1);

  /* render lines */
  int c;
  for (int i = 0; i < env->g->rows; i++) {
    SDL_Rect rect2;

    c = (rect1.w / 6);
    int j = i * c;
    rect2.x = w / 10 + j;
    rect2.y = h / 8;
    rect2.w = (w - 2 * (w / 10)) / 6;
    rect2.h = h - 2 * (h / 8);

    SDL_SetRenderDrawColor(ren, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderDrawRect(ren, &rect2);
  }

  /* render cols */
  int k;
  for (int i = 0; i < 6; i++) {
    SDL_Rect rect3;

    k = (rect1.h / 6);
    int j = i * k;
    rect3.x = w / 10;
    rect3.y = h / 8 + j;
    rect3.w = (w - 2 * (w / 10));
    rect3.h = (h - 2 * (h / 8)) / 6;

    SDL_SetRenderDrawColor(ren, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderDrawRect(ren, &rect3);
  }
  /* render game texture */

  SDL_QueryTexture(env->g, NULL, NULL, &rect1.w, &rect1.h);
  SDL_RenderCopy(ren, env->g, NULL, &rect1);
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  int w, h;
  SDL_GetWindowSize(win, &w, &h);
  if (e->type == SDL_QUIT) {
    return true;
  }
#ifdef __ANDROID__ /*             \
   if(e->type == SDL_FINGERDOWN){ \
     switch (e->key.keysym.sym) { \
       case SDLK_LEFT:            \
         env->bomb_x -= 10;       \
         break;                   \
       case SDLK_RIGHT:           \
         env->bomb_x += 10;       \
         break;                   \
       case SDLK_UP:              \
         env->bomb_y -= 10;       \
         break;                   \
       case SDLK_DOWN:            \
         env->bomb_y += 10;       \
         break;                   \
       case SDLK_ESCAPE:          \
         return true;             \
         break;                   \
     }                            \
   }                              \
   */
#else
  if(e->type == SDL_MOUSEBUTTONDOWN){
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);
    bool, test1, test2, test3, test 4;
    for(int i=0; i< env->g->rows-1; i++){
      for(int j=0; j<env->g->cols-1; j++){
        test1 = mouse.x > env->position[i][j].x && mouse.y < env->position[i][j].y;
        test2 = env->position[i+1][j].x > mouse.x && env->position[i+1][j].y > mouse.y;
        test3 = env->position[i][j+1].x < mouse.x && env->position[i][j+1].y < mouse.y;
        test4 = env->position[i+1][j+1].x < mouse.x && env->position[i+1][j+1].y;
        if(test1&&test2&&test3&&test4){
          if(game_get_square(env->g, i, j) == S_EMPTY){
            if(game_check_move(env->g, i, j, S_ZERO)){
              game_play_move(env->g, i, j, S_ZERO);
            }
          }
          if(game_get_square(env->g, i, j) == S_ZERO){
            if(game_check_move(env->g, i, j, S_ONE)){
              game_play_move(env->g, i, j, S_ONE);
            }
          }
          if(game_get_square(env->g, i, j) == S_ONE){
            if(game_check_move(env->g, i, j, S_EMPTY)){
              game_play_move(env->g, i, j, S_EMPTY);
            }
          }
          return true;
        }
      }
    }
    return true;
  }
  else if(SDLK_h == e->type || SDLK_r == e->type || SDLK_q == e->type ||SDLK_z == e->type || SDLK_y== e->type || SDLK_s== e->type){
    if(SDLK_h == e->type){
      SDL_Window * help = SDL_CreateWindow("> action: help", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH/2, SCREEN_HEIGHT/2,SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
      if (!help) ERROR("Error: SDL_CreateWindow (%s)", SDL_GetError());
      int w, h;

      SDL_Renderer* renn = SDL_CreateRenderer(
      win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
      Env *e;
      SDL_GetWindowSize(help, &w, &h);
      e->background = IMG_LoadTexture(renn, BACKGROUND_HELP);
      if (!e->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND_HELP);

      SDL_Color color = {0, 0, 0, 255};
      TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE);
      if (!font) ERROR("TTF_OpenFont: %s\n", FONT);
      TTF_SetFontStyle(font, TTF_STYLE_BOLD);
      SDL_Surface* surf = TTF_RenderText_Blended(font, "
      - press square of the game to put a empty/zero/white\n
      - press 'r' to restart\n
      - press 'q' to quit\n
      - press 'z' to cancel last move\n
      - press 'y' to replay last move cancel\n
      - press 's' to save current game state", color);
      env->text = SDL_CreateTextureFromSurface(renn, surf);
      SDL_FreeSurface(surf);
      TTF_CloseFont(font);
      return true;
    }
    if(SDLK_r == e->type){
      game_restart(env->g);
      return true;
    }
    if(SDLK_q == e->type){
      clean(win, ren, env);
        IMG_Quit();
        TTF_Quit();
        SDL_Quit();
    }
    if(SDLK_z == e->type){
      game_undo(env->g);
      return true;
    }
    if(SDLK_y == e->type){
      game_redo(env->g);
      return true;
    }
    if(SDLK_s == e->type){
      
      return true;
    }
  }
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
  SDL_DestroyTexture(env->game);
  gmae_delete(env->g);
  free(env);
}

/* **************************************************************** */

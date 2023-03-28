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
#include "game_struct.h"
#include "game_tools.h"

/* **************************************************************** */

#define FONT "arial.ttf"
#define FONTSIZE 20
#define IMMUTABLE_ONE "2.png"
#define IMMUTABLE_ZERO "4.png"
#define ZERO "3.png"
#define ONE "1.png"

/* **************************************************************** */

struct Env_t {
  SDL_Texture *background;
  game g;
  SDL_Texture *text;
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
  env->g_x = w / 8;
  env->g_y = h / 8;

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

  env->g = game_default();

  /* init bomb texture from PNG image */
  env->zero = IMG_LoadTexture(ren, ZERO);
  if (!env->zero) ERROR("IMG_LoadTexture: %s\n", ZERO);

  env->one = IMG_LoadTexture(ren, ONE);
  if (!env->one) ERROR("IMG_LoadTexture: %s\n", ONE);
  env->immutable_zero = IMG_LoadTexture(ren, IMMUTABLE_ZERO);
  if (!env->immutable_zero) ERROR("IMG_LoadTexture: %s\n", IMMUTABLE_ZERO);

  env->immutable_one = IMG_LoadTexture(ren, IMMUTABLE_ONE);
  if (!env->immutable_one) ERROR("IMG_LoadTexture: %s\n", IMMUTABLE_ONE);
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
  for (int i = 0; i < 6; i++) {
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
  SDL_Rect rect4;

  rect4.y = (h / 8);
  int a = ((w / 10) / (env->g->cols));
  int p = 0;
  int p2 = 0;
  int a2 = ((h / 8) / (env->g->rows));
  int l = 0;
  for (int i = 0; i < env->g->cols; i++) {
    for (int j = 0; j < env->g->rows; j++) {
      l += (p * a);
      rect4.x = ((w / 10) + l);

      if (game_get_square(env->g, i, j) == S_ONE) {
        SDL_QueryTexture(env->one, NULL, NULL, &rect4.w, &rect4.h);
        rect4.w = ((rect1.w) / (env->g->cols));
        rect4.h = ((rect1.h) / (env->g->rows));
        SDL_RenderCopy(ren, env->one, NULL, &rect4);

      } else if (game_get_square(env->g, i, j) == S_ZERO) {
        SDL_QueryTexture(env->zero, NULL, NULL, &rect4.w, &rect4.h);
        rect4.w = ((rect1.w) / (env->g->cols));
        rect4.h = ((rect1.h) / (env->g->rows));
        SDL_RenderCopy(ren, env->zero, NULL, &rect4);

      } else if (game_get_square(env->g, i, j) == S_IMMUTABLE_ONE) {
        SDL_QueryTexture(env->immutable_one, NULL, NULL, &rect4.w, &rect4.h);
        rect4.w = ((rect1.w) / (env->g->cols));
        rect4.h = ((rect1.h) / (env->g->rows));
        SDL_RenderCopy(ren, env->immutable_one, NULL, &rect4);

      } else if (game_get_square(env->g, i, j) == S_IMMUTABLE_ZERO) {
        SDL_QueryTexture(env->immutable_zero, NULL, NULL, &rect4.w, &rect4.h);
        rect4.w = ((rect1.w) / (env->g->cols));
        rect4.h = ((rect1.h) / (env->g->rows));
        SDL_RenderCopy(ren, env->immutable_zero, NULL, &rect4);
      } else {
      }
      p++;
    }
    l = 0;
    int k2 = a2 * p2;
    rect4.y = ((h / 8) + k2);
    p2++;
  }
}

/* **************************************************************** */

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  if (e->type == SDL_QUIT) {
    return true;
  }

  /* PUT YOUR CODE HERE TO PROCESS EVENTS */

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
  free(env);
}

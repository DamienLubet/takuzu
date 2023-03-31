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
#define WIN "res/win.png"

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
  SDL_Texture *win;
};

/* **************************************************************** */

char *help_message() {
  char *help =
      "- click to change square at square (i, j)\n"
      "- press 'r' to restart\n"
      "- press 'ESQ' to quit\n"
      "- press 'z' to cancel last move\n"
      "- press 'y' to replay last move cancel\n"
      "- press 's' to save current game state as save.txt\n"
      "- press 'o' to get the solution of the game\n";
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

  if (argc == 2) {
    env->g = game_load(argv[1]);
  } else {
    env->g = game_default();
  }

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

  env->win = IMG_LoadTexture(ren, WIN);
  if (!env->win) ERROR("IMG_LoadTexture: %s\n", WIN);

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
  SDL_RenderCopy(ren, env->background, NULL, NULL);

  /* render text texture */
  SDL_QueryTexture(env->text, NULL, NULL, &rect.w, &rect.h);
  rect.x = w / 2 - rect.w / 2;
  rect.y = h / 34;
  SDL_RenderCopy(ren, env->text, NULL, &rect);

  /* render rectangle border game texture */
  const int merge_width = (w / 10);
  const int merge_height = (h / 8);
  const int game_width = w - 2 * merge_width;
  const int game_height = h - 2 * merge_height;
  const int cord_x = w / 10;
  const int cord_y = h / 8;
  const int width_case = (game_width / game_nb_cols(env->g));
  const int height_case = (game_height / game_nb_rows(env->g));

  /* render grill texture */
  SDL_Rect grill;
  SDL_QueryTexture(env->grille, NULL, NULL, &grill.w, &grill.h);
  grill.x = cord_x;
  grill.y = cord_y;
  grill.w = game_width;
  grill.h = game_height;
  SDL_RenderCopy(ren, env->grille, NULL, &grill);

  /* render rectangle rows */

  for (int i = 0; i < game_nb_cols(env->g); i++) {
    SDL_Rect row;
    int j = i * width_case;
    row.x = cord_x + j;
    row.y = cord_y;
    row.w = (w - 2 * cord_x) / game_nb_cols(env->g);
    row.h = h - 2 * cord_y;

    SDL_SetRenderDrawColor(ren, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderDrawRect(ren, &row);
  }

  /* render rectangle cols */

  for (int i = 0; i < game_nb_rows(env->g); i++) {
    SDL_Rect cols;
    int j = i * height_case;
    cols.x = cord_x;
    cols.y = cord_y + j;
    cols.w = (w - 2 * cord_x);
    cols.h = (h - 2 * cord_y) / game_nb_rows(env->g);
    SDL_SetRenderDrawColor(ren, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderDrawRect(ren, &cols);
  }

  /* render game texture */

  SDL_Rect rect4;
  // get on the first square

  for (int i = 0; i < game_nb_cols(env->g); i++) {
    for (int j = 0; j < game_nb_rows(env->g); j++) {
      // move forward square by square
      SDL_Rect rect_case;
      rect_case.x = (cord_x + (j * width_case));
      rect_case.y = (cord_y + (i * height_case));
      rect_case.w = width_case;
      rect_case.h = height_case;

      if (game_has_error(env->g, i, j) != 0) {
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 255, 0, 0, 170);  // Rouge
        // Dessin du rectangle rempli avec la couleur de fond
        SDL_RenderFillRect(ren, &rect_case);
      }

      if (game_get_square(env->g, i, j) == S_ONE) {
        SDL_QueryTexture(env->one, NULL, NULL, &rect4.w, &rect4.h);
        SDL_RenderCopy(ren, env->one, NULL, &rect_case);
      } else if (game_get_square(env->g, i, j) == S_ZERO) {
        SDL_QueryTexture(env->zero, NULL, NULL, &rect4.w, &rect4.h);
        SDL_RenderCopy(ren, env->zero, NULL, &rect_case);
      } else if (game_get_square(env->g, i, j) == S_IMMUTABLE_ONE) {
        SDL_QueryTexture(env->immutable_one, NULL, NULL, &rect4.w, &rect4.h);
        SDL_RenderCopy(ren, env->immutable_one, NULL, &rect_case);
      } else if (game_get_square(env->g, i, j) == S_IMMUTABLE_ZERO) {
        SDL_QueryTexture(env->immutable_zero, NULL, NULL, &rect4.w, &rect4.h);
        SDL_RenderCopy(ren, env->immutable_zero, NULL, &rect_case);
      }
    }
  }

  if (game_is_over(env->g) == true) {
    /* Get image dimensions */
    int imgWidth, imgHeight;
    SDL_QueryTexture(env->win, NULL, NULL, &imgWidth, &imgHeight);
    /* Center image */
    SDL_Rect dstRect;
    dstRect.x = (w - imgWidth) / 2;
    dstRect.y = (h - imgHeight) / 2;
    dstRect.w = imgWidth;
    dstRect.h = imgHeight;
    SDL_RenderCopy(ren, env->win, NULL, &dstRect);
  }
}
/*************************************************************************/

bool process(SDL_Window *win, SDL_Renderer *ren, Env *env, SDL_Event *e) {
  int w, h;

  if (e->type == SDL_QUIT) {
    return true;
  }
  if (game_is_over(env->g) == true) {
    if (e->type == SDL_KEYDOWN) {
      switch (e->key.keysym.sym) {
        case SDLK_ESCAPE:
          return true;
          break;
      }
    }
    return false;
  }
  SDL_GetWindowSize(win, &w, &h);
  const int merge_width = (w / 10);
  const int merge_height = (h / 8);
  const int game_width = w - 2 * merge_width;
  const int game_height = h - 2 * merge_height;
  const int cord_x = w / 10;
  const int cord_y = h / 8;
  const int width_case = (game_width / game_nb_cols(env->g));
  const int height_case = (game_height / game_nb_rows(env->g));

  if (e->type == SDL_MOUSEBUTTONDOWN) {
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);

    int x = mouse.x;
    int y = mouse.y;

    for (int i = 0; i < game_nb_cols(env->g); i++) {
      int x1 = (cord_x + (i * width_case));
      int x2 = (cord_x + ((i + 1) * width_case));

      if ((x > x1) && (x < x2)) {
        for (int j = 0; j < game_nb_rows(env->g); j++) {
          int y1 = (cord_y + (j * height_case));
          int y2 = (cord_y + ((j + 1) * height_case));
          if ((y > y1) && (y < y2)) {
            if (game_get_square(env->g, j, i) == S_EMPTY) {
              game_play_move(env->g, j, i, S_ZERO);
            } else if (game_get_square(env->g, j, i) == S_ZERO) {
              game_play_move(env->g, j, i, S_ONE);
            } else if (game_get_square(env->g, j, i) == S_ONE) {
              game_play_move(env->g, j, i, S_EMPTY);
            }
          }
        }
      }
    }
  } else if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
      case SDLK_h:
        // affiche une fenêtre pop-up contenant les messages d'aide
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Help",
                                 help_message(), NULL);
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
      case SDLK_o:
        if (!game_solve(env->g)) {
          // affiche une fenêtre pop_up si le jeu n'a pas de solution
          char *save = "The game has no solution\n";
          SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Solution", save,
                                   NULL);
        }
        break;
      case SDLK_s:
        game_save(env->g, "save.txt");
        // affiche une fenêtre pop_up quand le jeu est sauvegardé
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Save",
                                 "The game is save in the file save.txt ",
                                 NULL);
        break;
      case SDLK_ESCAPE:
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
  game_delete(env->g);
  free(env);
}

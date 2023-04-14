// SDL2 Demo by aurelien.esnard@u-bordeaux.f
#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"
#include "game_random.h"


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
      "- press 'z' to cancel last move\n"
      "- press 'y' to replay last move cancel\n"
      "- press 's' to save current game state as save.txt\n"
      "- press 'o' to get the solution of the game\n"
      "- press 'r' to restart\n"
      "- press 'ESQ' to quit\n";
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
      TTF_RenderText_Blended(font, "> Press h for help",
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

  /* calculate new grid position and dimensions based on window size */
  const int merge_width = (w / 10);
  const int merge_height = (h / 10);
  const int game_width = w - 2 * merge_width;
  const int game_height = h - 2 * merge_height;
  const int cord_x = w / 10;
  const int cord_y = h / 10;
  const int max_cols_rows = fmax(game_nb_cols(env->g), game_nb_rows(env->g));

  /*size case*/
  const int width_case = (game_width / max_cols_rows);
  const int height_case = (game_height / max_cols_rows);
  const int size = fmin(width_case, height_case);

  /*size grid*/
  const int grid_width = size * game_nb_cols(env->g);
  const int grid_height = size * game_nb_rows(env->g);
  const int grid_x = cord_x + (game_width - grid_width) / 2;
  const int grid_y = cord_y + (game_height - grid_height) / 2;

  /* render grill texture */
  SDL_Rect grill;
  SDL_QueryTexture(env->grille, NULL, NULL, &grill.w, &grill.h);
  grill.x = grid_x;
  grill.y = grid_y;
  grill.w = grid_width;
  grill.h = grid_height;
  SDL_RenderCopy(ren, env->grille, NULL, &grill);

  for (int i = 0; i < game_nb_rows(env->g); i++) {
    for (int j = 0; j < game_nb_cols(env->g); j++) {
      // Calculate the position and dimensions of the current square
      int x = grid_x + j * size;
      int y = grid_y + i * size;

      // Set the texture for the current square based on its value
      SDL_Texture *texture;
      switch (game_get_square(env->g, i, j)) {
        case S_ZERO:
          texture = env->zero;
          break;
        case S_ONE:
          texture = env->one;
          break;
        case S_IMMUTABLE_ZERO:
          texture = env->immutable_zero;
          break;
        case S_IMMUTABLE_ONE:
          texture = env->immutable_one;
          break;
        default:
          texture = NULL;
          break;
      }

      SDL_Rect rect = {x, y, size, size};
      SDL_RenderCopy(ren, texture, NULL, &rect);

      /*Draw white border around the square*/
      SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
      SDL_Rect border = {x, y, size, size};
      SDL_RenderDrawRect(ren, &border);

      /*If the square has an error, render a red overlay*/
      if (game_has_error(env->g, i, j)) {
        SDL_Rect error_rect = {x, y, size, size};
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 255, 0, 0, 120);
        SDL_RenderFillRect(ren, &error_rect);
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
  SDL_GetWindowSize(win, &w, &h);

  if (e->type == SDL_QUIT) {
    return true;
  }

  /*If the game is won, we can only quit the game*/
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

  /* get grid position and dimensions based on window size */
  const int merge_width = (w / 10);
  const int merge_height = (h / 10);
  const int game_width = w - 2 * merge_width;
  const int game_height = h - 2 * merge_height;
  const int cord_x = w / 10;
  const int cord_y = h / 10;
  const int max_cols_rows = fmax(game_nb_cols(env->g), game_nb_rows(env->g));

  /*size case*/
  const int width_case = (game_width / max_cols_rows);
  const int height_case = (game_height / max_cols_rows);
  const int size = fmin(width_case, height_case);

  /*size grid*/
  const int grid_width = size * game_nb_cols(env->g);
  const int grid_height = size * game_nb_rows(env->g);
  const int grid_x = cord_x + (game_width - grid_width) / 2;
  const int grid_y = cord_y + (game_height - grid_height) / 2;

  /*the event is a mouse click*/
  if (e->type == SDL_MOUSEBUTTONDOWN) {
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);

    /* Retrieve the coordinates of the square if inside the grid */
    if (mouse.x >= grid_x && mouse.x <= grid_x + grid_width &&
        mouse.y >= grid_y && mouse.y <= grid_y + grid_height) {
      int y = (mouse.x - grid_x) / size;
      int x = (mouse.y - grid_y) / size;

      /*Modifies the square after a click*/
      if (game_get_square(env->g, x, y) == S_EMPTY) {
        game_play_move(env->g, x, y, S_ZERO);
      } else if (game_get_square(env->g, x, y) == S_ZERO) {
        game_play_move(env->g, x, y, S_ONE);
      } else if (game_get_square(env->g, x, y) == S_ONE) {
        game_play_move(env->g, x, y, S_EMPTY);
      }
    }
    /*the event is a key pressed*/
  } else if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
      case SDLK_h:
        /*Display a pop-up containing help messages*/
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
          /*Display a pop-up if the game has no solution*/
          char *save = "The game has no solution\n";
          SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Solution", save,
                                   NULL);
        }
        break;
      case SDLK_s:
        game_save(env->g, "save.txt");
        /*Display a pop-up when the game is saved*/
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Save",
                                 "The game is save in the file save.txt ",
                                 NULL);
        break;
      case SDLK_ESCAPE:
        /*exit the game*/
        return true;
    }
  }
  return false;
}

/* **************************************************************** */

void clean(SDL_Window *win, SDL_Renderer *ren, Env *env) {
  SDL_DestroyTexture(env->background);
  SDL_DestroyTexture(env->text);
  SDL_DestroyTexture(env->zero);
  SDL_DestroyTexture(env->one);
  SDL_DestroyTexture(env->immutable_one);
  SDL_DestroyTexture(env->immutable_zero);
  SDL_DestroyTexture(env->win);
  game_delete(env->g);
  free(env);
}

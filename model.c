#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent textures from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_struct.h"

/* **************************************************************** */

#define BACKGROUND_FN "res/background.png"
#define EMPTY_FN "res/empty.png"
#define ENDPOINT_FN "res/endpoint.png"
#define SEGMENT_FN "res/segment.png"
#define TEE_FN "res/tee.png"
#define CORNER_FN "res/corner.png"
#define CROSS_FN "res/cross.png"
#define HELP "res/help.png"
#define VICTORY "res/victory.png"

/* **************************************************************** */

struct Env_t {
  SDL_Texture* background;
  SDL_Texture* empty;
  SDL_Texture* endpoint;
  SDL_Texture* segment;
  SDL_Texture* tee;
  SDL_Texture* corner;
  SDL_Texture* cross;
  SDL_Texture* help;
  SDL_Texture* victory;
  bool show_help;
  bool game_is_won;
  game grid;
  SDL_Rect* grille;
};

/* **************************************************************** */

Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[]) {
  Env* env = malloc(sizeof(struct Env_t));

  /* Assign a game to the grid */
  game g = game_default();
  env->grid = g;
  int rows = game_nb_rows(env->grid);
  int cols = game_nb_cols(env->grid);

  /* Get window size */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  int width = w / cols;   // cell width
  int height = h / rows;  // cell height

  /* Allocate memory for rendering grid */
  env->grille = (SDL_Rect*)malloc(rows * cols * sizeof(SDL_Rect));
  if (!env->grille) {
    printf("Memory allocation error for the grid\n");
    free(env);
    return NULL;
  }

  /* Initialize grid cells */
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      int index = i * cols + j;
      env->grille[index].x = j * width;
      env->grille[index].y = i * height;
      env->grille[index].w = width;
      env->grille[index].h = height;
    }
  }

  /* Load textures */
  env->background = IMG_LoadTexture(ren, BACKGROUND_FN);
  env->empty = IMG_LoadTexture(ren, EMPTY_FN);
  env->endpoint = IMG_LoadTexture(ren, ENDPOINT_FN);
  env->segment = IMG_LoadTexture(ren, SEGMENT_FN);
  env->tee = IMG_LoadTexture(ren, TEE_FN);
  env->corner = IMG_LoadTexture(ren, CORNER_FN);
  env->cross = IMG_LoadTexture(ren, CROSS_FN);
  env->help = IMG_LoadTexture(ren, HELP);
  env->victory = IMG_LoadTexture(ren, VICTORY);

  /* Initialize game state */
  env->show_help = false;
  env->game_is_won = false;

  return env;
}

/* **************************************************************** */

void render(SDL_Window* win, SDL_Renderer* ren, Env* env) {
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  int rows = game_nb_rows(env->grid);
  int cols = game_nb_cols(env->grid);

  /* Select the smallest dimension (width or height) */
  int size = (w < h) ? w : h;

  /* Compute cell sizes */
  int width = size / cols - 2;
  int height = size / rows - 2;

  /* Compute offsets to center the grid */
  int res_x = (w - (cols * width)) / 2;
  int res_y = (h - (rows * height)) / 2;

  /* Update cell positions */
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      int index = i * cols + j;
      env->grille[index].x = j * width + res_x;
      env->grille[index].y = i * height + res_y;
      env->grille[index].w = width;
      env->grille[index].h = height;
    }
  }

  /* Render background */
  SDL_RenderCopy(ren, env->background, NULL, NULL);

  /* Render grid pieces */
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      int index = i * cols + j;
      shape s = game_get_piece_shape(env->grid, i, j);
      direction dir = game_get_piece_orientation(env->grid, i, j);

      SDL_Texture* texture = NULL;
      switch (s) {
        case EMPTY:
          texture = env->empty;
          break;
        case ENDPOINT:
          texture = env->endpoint;
          break;
        case SEGMENT:
          texture = env->segment;
          break;
        case TEE:
          texture = env->tee;
          break;
        case CORNER:
          texture = env->corner;
          break;
        case CROSS:
          texture = env->cross;
          break;
        default:
          continue;
      }

      SDL_Rect rect = env->grille[index];
      double angle = dir * 90;

      /* Render the piece with its rotation */
      SDL_RenderCopyEx(ren, texture, NULL, &rect, angle, NULL, SDL_FLIP_NONE);
    }
  }

  /* Render help screen */
  if (env->show_help) {
    SDL_Rect drect = {0, 0, w, h};
    SDL_RenderCopy(ren, env->help, NULL, &drect);
  }

  /* Render victory screen */
  if (env->game_is_won) {
    SDL_RenderCopy(ren, env->victory, NULL, NULL);
  }

  SDL_RenderPresent(ren);
}

/* **************************************************************** */

bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e) {
  if (e->type == SDL_QUIT) {
    return true;
  } else if (e->type == SDL_MOUSEBUTTONDOWN) {
    SDL_Point mouse;
    SDL_GetMouseState(&mouse.x, &mouse.y);

    int rows = game_nb_rows(env->grid);
    int cols = game_nb_cols(env->grid);

    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        int index = i * cols + j;
        SDL_Rect rect = env->grille[index];

        if (SDL_PointInRect(&mouse, &rect)) {
          if (e->button.button == SDL_BUTTON_LEFT)
            game_play_move(env->grid, i, j, 1);
          else if (e->button.button == SDL_BUTTON_RIGHT)
            game_play_move(env->grid, i, j, -1);

          env->game_is_won = game_won(env->grid);
          render(win, ren, env);
          return false;
        }
      }
    }
  } else if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
      case SDLK_h:
        env->show_help = !env->show_help;
        break;
      case SDLK_r:
        game_shuffle_orientation(env->grid);
        env->game_is_won = false;
        break;
      case SDLK_z:
        game_undo(env->grid);
        break;
      case SDLK_y:
        game_redo(env->grid);
        break;
      case SDLK_x:
        game_reset_orientation(env->grid);
        break;
      case SDLK_s:
        game_save(env->grid, "JEU_SDL.txt");
        break;
      case SDLK_l:
        env->grid = game_load("JEU_SDL.txt");
        break;
      case SDLK_q:
        return true;
    }
    render(win, ren, env);
  }
  return false;
}

/* **************************************************************** */

void clean(SDL_Window* win, SDL_Renderer* ren, Env* env) {
  if (!env) return;
  SDL_DestroyTexture(env->background);
  free(env->grille);
  free(env);
}

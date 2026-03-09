#include <stdlib.h>
#include <time.h>

#include "add_edge.c"
#include "game_struct.h"

game game_load(char* filename) {
  if (filename == NULL) {
    fprintf(stderr, "Erreur : nom de fichier nul\n");
    return NULL;
  }

  FILE* f = fopen(filename, "r");
  if (f == NULL) {
    fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", filename);
    return NULL;
  }

  int nb_rows, nb_cols, wrapping;
  if (fscanf(f, "%d %d %d", &nb_rows, &nb_cols, &wrapping) != 3) {
    fprintf(stderr, "Erreur lors de la lecture des dimensions\n");
    fclose(f);
    return NULL;
  }

  shape* shapes = malloc(nb_rows * nb_cols * sizeof(shape));
  direction* directions = malloc(nb_rows * nb_cols * sizeof(direction));

  if (shapes == NULL || directions == NULL) {
    fprintf(stderr, "Erreur d'allocation mémoire\n");
    fclose(f);
    free(shapes);
    free(directions);
    return NULL;
  }

  char s, d;
  for (int i = 0; i < nb_rows; i++) {
    for (int j = 0; j < nb_cols; j++) {
      int index = i * nb_cols + j;

      if (fscanf(f, " %c%c", &s, &d) != 2) {
        fprintf(stderr, "Erreur de lecture des données à (%d,%d)\n", i, j);
        fclose(f);
        free(shapes);
        free(directions);
        return NULL;
      }

      switch (s) {
        case 'E':
          shapes[index] = EMPTY;
          break;
        case 'N':
          shapes[index] = ENDPOINT;
          break;
        case 'S':
          shapes[index] = SEGMENT;
          break;
        case 'C':
          shapes[index] = CORNER;
          break;
        case 'T':
          shapes[index] = TEE;
          break;
        case 'X':
          shapes[index] = CROSS;
          break;
        default:
          fprintf(stderr, "Erreur: forme inconnue '%c' à (%d,%d).\n", s, i, j);
          fclose(f);
          free(shapes);
          free(directions);
          return NULL;
      }

      switch (d) {
        case 'N':
          directions[index] = NORTH;
          break;
        case 'E':
          directions[index] = EAST;
          break;
        case 'S':
          directions[index] = SOUTH;
          break;
        case 'W':
          directions[index] = WEST;
          break;
        default:
          fprintf(stderr, "Erreur: direction inconnue '%c' à (%d,%d).\n", d, i, j);
          fclose(f);
          free(shapes);
          free(directions);
          return NULL;
      }
    }
  }

  fclose(f);

  printf("Jeu chargé avec succès.\n");

  game g = game_new_ext(nb_rows, nb_cols, shapes, directions, wrapping);
  free(shapes);
  free(directions);
  return g;
}

void game_save(cgame g, char* filename) {
  if (g == NULL || filename == NULL) {
    fprintf(stderr, "Erreur\n");
    return;
  }

  FILE* file = fopen(filename, "w");
  if (file == NULL) {
    fprintf(stderr, "Erreur lors de l'ouverture du fichier\n");
    return;
  }

  fprintf(file, "%d %d %d\n", g->nb_rows, g->nb_cols, g->wrapping);

  for (uint i = 0; i < g->nb_rows; i++) {
    for (uint j = 0; j < g->nb_cols; j++) {
      shape s = game_get_piece_shape(g, i, j);
      direction d = game_get_piece_orientation(g, i, j);

      char s_char, d_char;

      switch (s) {
        case EMPTY:
          s_char = 'E';
          break;
        case ENDPOINT:
          s_char = 'N';
          break;
        case SEGMENT:
          s_char = 'S';
          break;
        case CORNER:
          s_char = 'C';
          break;
        case TEE:
          s_char = 'T';
          break;
        case CROSS:
          s_char = 'X';
          break;
        default:
          s_char = '_';
          break;
      }

      switch (d) {
        case NORTH:
          d_char = 'N';
          break;
        case EAST:
          d_char = 'E';
          break;
        case SOUTH:
          d_char = 'S';
          break;
        case WEST:
          d_char = 'W';
          break;
        default:
          d_char = '_';
          break;
      }

      fprintf(file, "%c%c", s_char, d_char);

      // Espace entre les cellules sauf pour la dernière colonne
      if (j < g->nb_cols - 1) {
        fprintf(file, " ");
      }
    }
    fprintf(file, "\n");
  }

  fclose(file);

  printf("Jeu sauvegardé avec succès.\n");
}

game game_random(uint nb_rows, uint nb_cols, bool wrapping, uint nb_empty, uint nb_extra) {
  if (nb_rows * nb_cols < 2 || nb_empty > (nb_rows * nb_cols - 2)) return NULL;

  game g = game_new_empty_ext(nb_rows, nb_cols, wrapping);

  // Initialisation du générateur aléatoire
  srand(time(NULL));

  // Étape 1 : placer deux pièces connectées
  while (true) {
    uint i = rand() % nb_rows;
    uint j = rand() % nb_cols;
    direction d = rand() % NB_DIRS;

    uint ni, nj;
    if (!game_get_ajacent_square(g, i, j, d, &ni, &nj)) continue;
    if (game_get_piece_shape(g, i, j) != EMPTY || game_get_piece_shape(g, ni, nj) != EMPTY) continue;

    _add_edge(g, i, j, d);
    break;
  }

  // Ensemble des cases connectées
  uint nb_total = nb_rows * nb_cols;
  uint nb_pieces = nb_total - nb_empty;

  while (true) {
    // Compte actuel de pièces non vides
    uint count = 0;
    for (uint i = 0; i < nb_rows; i++) {
      for (uint j = 0; j < nb_cols; j++) {
        if (game_get_piece_shape(g, i, j) != EMPTY) count++;
      }
    }
    if (count >= nb_pieces) break;

    // Choisir une case candidate aléatoire
    uint i = rand() % nb_rows;
    uint j = rand() % nb_cols;
    if (game_get_piece_shape(g, i, j) == EMPTY) continue;

    direction d = rand() % NB_DIRS;
    uint ni, nj;
    if (!game_get_ajacent_square(g, i, j, d, &ni, &nj)) continue;
    if (game_get_piece_shape(g, ni, nj) != EMPTY) continue;

    _add_edge(g, i, j, d);
  }

  // Étape 3 : ajout de cycles (nb_extra)
  uint extras_added = 0;
  int tries = 0;
  while (extras_added < nb_extra && tries < 10000) {
    uint i = rand() % nb_rows;
    uint j = rand() % nb_cols;
    if (game_get_piece_shape(g, i, j) == EMPTY) { tries++; continue; }

    direction d = rand() % NB_DIRS;
    uint ni, nj;
    if (!game_get_ajacent_square(g, i, j, d, &ni, &nj)) { tries++; continue; }
    if (game_get_piece_shape(g, ni, nj) == EMPTY) { tries++; continue; }

    if (!game_has_half_edge(g, i, j, d) && !game_has_half_edge(g, ni, nj, OPPOSITE_DIR(d))) {
      if (_add_edge(g, i, j, d)) extras_added++;
    }
    tries++;
  }

  return g;
}


bool game_solve_rec(game g, int i, int j, uint* p_count) {
  if (i == game_nb_rows(g)) {
    return game_won(g);
  }

  int i_next = i, j_next = j + 1;
  if (j_next == game_nb_cols(g)) {
    i_next++;
    j_next = 0;
  }

  shape s = game_get_piece_shape(g, i, j);

  if (s == EMPTY || s == CROSS) {
    return game_solve_rec(g, i_next, j_next, p_count);
  }

  direction original_orientation = game_get_piece_orientation(g, i, j);
  int max_rotations = (s == SEGMENT) ? 2 : NB_DIRS;

  for (int rotation = 0; rotation < max_rotations; rotation++) {
    game_set_piece_orientation(g, i, j, (original_orientation + rotation) % NB_DIRS);
    (*p_count)++;

    if (game_solve_rec(g, i_next, j_next, p_count)) {
      return true;
    }
  }

  game_set_piece_orientation(g, i, j, original_orientation);
  return false;
}

bool game_solve(game g) {
  uint move_count = 0;
  return game_solve_rec(g, 0, 0, &move_count);
}

void game_nb_solutions_rec(game g, int i, int j, unsigned long* count) {
  if (i == game_nb_rows(g)) {
    if (game_won(g)) {
      (*count)++;
    }
    return;
  }

  int i_next = i;
  int j_next = j + 1;

  if (j_next == game_nb_cols(g)) {
    i_next++;
    j_next = 0;
  }

  shape s = game_get_piece_shape(g, i, j);

  if (s == EMPTY || s == CROSS) {
    game_nb_solutions_rec(g, i_next, j_next, count);
    return;
  }

  direction original_orientation = game_get_piece_orientation(g, i, j);
  int max_rotations = (s == SEGMENT) ? 2 : NB_DIRS;

  for (int rotation = 0; rotation < max_rotations; rotation++) {
    game_set_piece_orientation(g, i, j, (original_orientation + rotation) % NB_DIRS);
    game_nb_solutions_rec(g, i_next, j_next, count);
  }
  game_set_piece_orientation(g, i, j, original_orientation);
}

uint game_nb_solutions(cgame g) {
  unsigned long* count = malloc(sizeof(unsigned long));
  assert(count);
  *count = 0;

  game_nb_solutions_rec(g, 0, 0, count);

  uint result = (uint)(*count);
  free(count);

  return result;
}

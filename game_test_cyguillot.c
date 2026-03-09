#include "game_struct.h"

bool test_dummy(char* car) {
  if (strcmp(car, "dummy") == 0) {
    return true;
  }
  return false;
}

bool test_game_is_connected(void) {
  game init_g = game_default();
  game solution_g = game_default_solution();
  if (init_g == NULL || solution_g == NULL) {
    printf("Test is_connected échoué : init_g ou solution_g est NULL.\n");
    return false;
  }
  if (game_is_connected(solution_g) && !game_is_connected(init_g)) {
    game_delete(init_g);
    game_delete(solution_g);
    printf("Test is_connected réussi.\n");
    return true;
  }
  game_delete(init_g);
  game_delete(solution_g);
  printf("Test is_connected échoué.\n");
  return false;
}

bool test_game_get_piece_shape(void) {
  shape good_shape = CORNER;  // shape de la case (0, 0)
  game g = game_default();
  if (g == NULL) {
    fprintf(stderr, "pointeur null");
    return false;
  }
  shape recup_shape = game_get_piece_shape(g, 0, 0);
  if (recup_shape == good_shape) {
    return true;
  }
  return false;
}

bool test_game_get_piece_orientation(void) {
  direction good_direction = WEST;  // direction de la case (0, 0)
  game g = game_default();
  if (g == NULL) {
    fprintf(stderr, "pointeur null");
    exit(EXIT_FAILURE);
  }
  direction recup_direction = game_get_piece_orientation(g, 0, 0);
  if (recup_direction == good_direction) {
    return true;
  }
  return false;
}

bool test_game_reset_orientation(void) {
  shape shapes[DEFAULT_SIZE * DEFAULT_SIZE];
  direction orientation[DEFAULT_SIZE * DEFAULT_SIZE];
  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    orientation[i] = EAST;
    shapes[i] = SEGMENT;
  }

  game new = game_new(shapes, orientation);
  if (new == NULL) {
    printf("Test reset_orientation échoué : jeu est NULL.\n");
    return false;
  }

  game_reset_orientation(new);

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_orientation(new, i, j) != NORTH) {
        printf("Test reset_orientation échoué : pièce à (%d, %d) n'est pas orientée NORTH.\n", i, j);
        game_delete(new);
        return false;
      }
    }
  }

  game_delete(new);
  printf("Test reset_orientation réussi.\n");
  return true;
}

bool test_game_shuffle_orientation(void) {  // DEFAULT SIZE
  shape shapes[DEFAULT_SIZE * DEFAULT_SIZE];
  direction orientation[DEFAULT_SIZE * DEFAULT_SIZE];
  for (int i = 0; i < DEFAULT_SIZE * DEFAULT_SIZE; i++) {
    orientation[i] = EAST;
    shapes[i] = SEGMENT;
  }
  game new = game_new(shapes, orientation);
  game_print(new);
  if (new == NULL) {
    printf("Test shuffle_orientation échoué : jeu est NULL.\n");
    return false;
  }
  game_shuffle_orientation(new);
  game_print(new);
  if (game_get_piece_orientation(new, 0, 0) != EAST && game_get_piece_orientation(new, 0, 1) != EAST) {
    game_delete(new);
    printf("Test shuffle_orientation réussi.\n");
    return true;
  }
  game_delete(new);
  printf("Test shuffle_orientation échoué.\n");
  return false;
}

bool test_game_play_move(void) {  // OUBLIES DES PILES
  game g = game_new_empty_ext(3, 3, true);
  if (!g) {
    fprintf(stderr, "Failed to create game\n");
    return false;
  }

  // Initial test move
  game_play_move(g, 1, 1, 1);
  if (game_get_piece_orientation(g, 1, 1) != EAST) {
    fprintf(stderr, "Error: expected EAST after one turn\n");
    game_delete(g);
    return false;
  }

  // Multiple moves
  game_play_move(g, 1, 1, 2);
  if (game_get_piece_orientation(g, 1, 1) != WEST) {
    fprintf(stderr, "Error: expected WEST after two additional turns\n");
    game_delete(g);
    return false;
  }
  game_delete(g);
  return true;
}
bool test_game_won(void) {
  game g_won = game_default_solution();
  game_print(g_won);

  bool well_paired = game_is_well_paired(g_won);
  bool connected = game_is_connected(g_won);

  if (!well_paired) {
    printf("Les pièces ne sont pas bien appariées.\n");
  }
  if (!connected) {
    printf("Le graphe n'est pas connecté.\n");
  }

  if (well_paired && connected) {
    game_delete(g_won);
    printf("Le jeu est gagné.\n");
    return true;
  }

  game_delete(g_won);
  printf("Le jeu n'est pas gagné.\n");
  return false;
}

bool test_game_nb_rows(void) {
  game g = game_new_empty_ext(3, 5, true);
  if (g == NULL) {
    fprintf(stderr, "pointeur null");
    exit(EXIT_FAILURE);
  }
  if (game_nb_rows(g) == 3) {
    game_delete(g);
    return true;
  }
  game_delete(g);
  return false;
}

bool test_game_nb_cols(void) {
  game g = game_new_empty_ext(3, 5, true);
  if (g == NULL) {
    fprintf(stderr, "pointeur null");
    exit(EXIT_FAILURE);
  }
  if (game_nb_cols(g) == 5) {
    game_delete(g);
    return true;
  }
  game_delete(g);
  return false;
}

int main(int argc, char* argv[]) {
  if (argc != 2) {
    fprintf(stderr, "You have to give two arguments at least !");
    return EXIT_FAILURE;
  }

  bool good = false;

  if (strcmp(argv[1], "dummy") == 0) {
    good = test_dummy(argv[1]);
  }

  else if (strcmp(argv[1], "game_is_connected") == 0) {
    good = test_game_is_connected();
  }

  else if (strcmp(argv[1], "game_get_piece_shape") == 0) {
    good = test_game_get_piece_shape();
  }

  else if (strcmp(argv[1], "game_get_piece_orientation") == 0) {
    good = test_game_get_piece_orientation();
  }

  else if (strcmp(argv[1], "game_reset_orientation") == 0) {
    good = test_game_reset_orientation();
  }

  else if (strcmp(argv[1], "game_shuffle_orientation") == 0) {
    good = test_game_shuffle_orientation();
  }

  else if (strcmp(argv[1], "game_play_move") == 0) {
    good = test_game_play_move();
  }

  else if (strcmp(argv[1], "game_won") == 0) {
    good = test_game_won();
  }

  else if (strcmp(argv[1], "game_nb_rows") == 0) {
    good = test_game_nb_rows();
  }

  else if (strcmp(argv[1], "game_nb_cols") == 0) {
    good = test_game_nb_cols();
  }

  return good ? EXIT_SUCCESS : EXIT_FAILURE;
}

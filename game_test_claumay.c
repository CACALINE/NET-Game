#include "game_struct.h"

bool test_dummy(char* car) {
  if (strcmp(car, "dummy") == 0) {
    return true;
  }
  return false;
}

/*-----------------------------------------------------------------------*/
/* TESTER 4 CAS: BON/BON, NULL/BON, BON/NULL, NULL/NULL */
bool test_game_new(void) {
  int SIZE = DEFAULT_SIZE * DEFAULT_SIZE;
  shape shapes[SIZE];
  direction orientations[SIZE];

  for (int c = 0; c < SIZE; c++) {
    shapes[c] = 0;
    orientations[c] = 0;
  }

  bool result = true;

  // Cas 1 : BON/BON
  game g1 = game_new(shapes, orientations);
  if (g1 == NULL) {
    printf(
        "Erreur dans le cas BON/BON: game_new retourné "
        "NULL.\n");
    result = false;
  } else {
    for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
        if (game_get_piece_shape(g1, i, j) != 0 || game_get_piece_orientation(g1, i, j) != 0) {
          printf(
              "Erreur dans le cas "
              "BON/BON à la case "
              "(%d, %d)\n",
              i, j);
          result = false;
          break;
        }
      }
    }
    game_delete(g1);
  }

  // Cas 2 : NULL/BON (shapes NULL, orientations valides)
  game g2 = game_new(NULL, orientations);
  if (g2 == NULL) {
    printf(
        "Erreur dans le cas NULL/BON: game_new retourné "
        "NULL.\n");
    result = false;
  } else {
    for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
        if (game_get_piece_shape(g2, i, j) != 0 || game_get_piece_orientation(g2, i, j) != 0) {
          printf(
              "Erreur dans le cas "
              "NULL/BON à la case "
              "(%d, %d)\n",
              i, j);
          result = false;
          break;
        }
      }
    }
    game_delete(g2);
  }

  // Cas 3 : BON/NULL (shapes valides, orientations NULL)
  game g3 = game_new(shapes, NULL);
  if (g3 == NULL) {
    printf(
        "Erreur dans le cas BON/NULL: game_new retourné "
        "NULL.\n");
    result = false;
  } else {
    for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
        if (game_get_piece_shape(g3, i, j) != 0 || game_get_piece_orientation(g3, i, j) != 0) {
          printf(
              "Erreur dans le cas "
              "BON/NULL à la case "
              "(%d, %d)\n",
              i, j);
          result = false;
          break;
        }
      }
    }
    game_delete(g3);
  }

  // Cas 4 : NULL/NULL (shapes NULL, orientations NULL)
  game g4 = game_new(NULL, NULL);
  if (g4 == NULL) {
    printf(
        "Erreur dans le cas NULL/NULL: game_new retourné "
        "NULL.\n");
    result = false;
  } else {
    for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
        if (game_get_piece_shape(g4, i, j) != 0 || game_get_piece_orientation(g4, i, j) != 0) {
          printf(
              "Erreur dans le cas "
              "NULL/NULL à la case "
              "(%d, %d)\n",
              i, j);
          result = false;
          break;
        }
      }
    }
    game_delete(g4);
  }

  return result;
}

/*-----------------------------------------------------------------------*/

bool test_game_print(void) {
  game g = game_default();
  if (g == NULL) {
    return false;
  }
  game_print(g);
  return true;
}

/*-----------------------------------------------------------------------*/

bool test_game_copy(void) {
  game g = game_default();
  if (g == NULL) {
    return false;
  }
  game g_copy = game_copy(g);
  if (g_copy == NULL) {
    return false;
  }

  int rows = game_nb_rows(g);
  int cols = game_nb_cols(g);

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (game_get_piece_shape(g_copy, i, j) != game_get_piece_shape(g, i, j) ||
          game_get_piece_orientation(g_copy, i, j) != game_get_piece_orientation(g, i, j)) {
        game_delete(g);
        game_delete(g_copy);
        return false;
      }
    }
  }

  game_delete(g);
  game_delete(g_copy);
  return true;
}

/*-----------------------------------------------------------------------*/

shape CORRECT_SHAPE[DEFAULT_SIZE * DEFAULT_SIZE] = {3, 1, 1, 3, 1, 4, 4, 4, 4, 4, 1, 1, 4,
                                                    1, 2, 1, 4, 4, 3, 2, 1, 4, 1, 1, 1};
direction CORRECT_DIRECTION[DEFAULT_SIZE * DEFAULT_SIZE] = {1, 3, 1, 2, 2, 1, 2, 2, 0, 3, 0, 0, 1,
                                                            3, 2, 1, 2, 0, 2, 0, 1, 0, 3, 0, 0};

bool test_game_default_solution(void) {
  game g_solution = game_default_solution();

  if (g_solution == NULL) {
    return false;
  }

  bool correct = true;

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      int index = i * DEFAULT_SIZE + j;
      shape actual_shape = game_get_piece_shape(g_solution, i, j);
      direction actual_direction = game_get_piece_orientation(g_solution, i, j);

      if (actual_shape != CORRECT_SHAPE[index] || actual_direction != CORRECT_DIRECTION[index]) {
        correct = false;
      }
    }
  }

  game_delete(g_solution);
  return correct;
}

/*-----------------------------------------------------------------------*/

bool test_game_set_piece_orientation(void) {
  game g = game_default();

  if (g == NULL) {
    return false;
  }

  uint i = 0;
  uint j = 0;
  direction orientation = game_get_piece_orientation(g, 0, 0);

  if (orientation == NORTH) {
    orientation = EAST;
  } else if (orientation == EAST) {
    orientation = SOUTH;
  } else if (orientation == SOUTH) {
    orientation = WEST;
  } else {
    orientation = NORTH;
  }

  assert(i < game_nb_rows(g) && j < game_nb_cols(g));

  game_set_piece_orientation(g, i, j, orientation);

  if (game_get_piece_orientation(g, 0, 0) == orientation) {
    game_delete(g);
    return true;
  }
  game_delete(g);
  return false;
}

/*-----------------------------------------------------------------------*/

bool test_game_set_piece_shape(void) {
  game g = game_default();

  if (g == NULL) {
    return false;
  }

  uint i = 0;
  uint j = 0;
  shape shape_type = game_get_piece_shape(g, 0, 0);

  if (shape_type == ENDPOINT) {
    shape_type = SEGMENT;
  } else if (shape_type == SEGMENT) {
    shape_type = CORNER;
  } else if (shape_type == CORNER) {
    shape_type = TEE;
  } else if (shape_type == TEE) {
    shape_type = CROSS;
  } else if (shape_type == CROSS) {
    shape_type = ENDPOINT;
  }

  assert(i < game_nb_rows(g) && j < game_nb_cols(g));

  game_set_piece_shape(g, i, j, shape_type);

  if (game_get_piece_shape(g, 0, 0) == shape_type) {
    game_delete(g);
    return true;
  }
  game_delete(g);
  return false;
}

/*-----------------------------------------------------------------------*/
/*
  NORTH = 0
  EAST = 1
  SOUTH = 2
  WEST = 3

  NOEDGE = 0
  MISMATCH = 1
  MATCH = 2

  Prendre une piece, tester les 3 états avec game_check_edge(g, i, j, direction)
  ou direction représente la pièce voisine avec qui on cherche l'état Tester en
  fonction de game_default
*/
bool test_game_check_edge(void) { /* A modif dans le cas d'un game wrapping*/
  game g = game_default();

  if (g == NULL) {
    return false;
  }

  if (game_check_edge(g, 1, 0, NORTH) != NOEDGE) {
    printf("Erreur: attendu NOEDGE pour (1, 0) direction NORTH\n");
    game_delete(g);
    return false;
  }
  if (game_check_edge(g, 1, 0, EAST) != MATCH) {
    printf("Erreur: attendu MATCH pour (1, 0) direction EAST\n");
    game_delete(g);
    return false;
  }
  if (game_check_edge(g, 1, 0, SOUTH) != MISMATCH) {
    printf(
        "Erreur: attendu MISMATCH pour (1, 0) direction "
        "SOUTH\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_game_new_ext(void) {
  int rows = 3;
  int cols = 5;
  int SIZE = rows * cols;
  shape shapes[SIZE];
  direction orientations[SIZE];

  for (int c = 0; c < SIZE; c++) {
    shapes[c] = 1;
    orientations[c] = 1;
  }

  bool result = true;

  // Cas 1 : BON/BON
  game g1 = game_new_ext(rows, cols, shapes, orientations, true);
  if (g1 == NULL && game_nb_rows(g1) != rows && game_nb_cols(g1) != cols && game_is_wrapping(g1) != true) {
    printf("Erreur d'initialisation dans le cas BON/BON\n");
    result = false;
  } else {
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        if (game_get_piece_shape(g1, i, j) != 1 || game_get_piece_orientation(g1, i, j) != 1) {
          printf(
              "Erreur dans le cas "
              "BON/BON à la case "
              "(%d, %d)\n",
              i, j);
          result = false;
          break;
        }
      }
    }
    game_delete(g1);
  }

  // Cas 2 : NULL/BON (shapes NULL, orientations valides)
  game g2 = game_new_ext(rows, cols, NULL, orientations, true);
  if (g2 == NULL && game_nb_rows(g2) != rows && game_nb_cols(g2) != cols && game_is_wrapping(g2) != true) {
    printf("Erreur dans le cas NULL/BON\n");
    result = false;
  } else {
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        if (game_get_piece_shape(g2, i, j) != 0 || game_get_piece_orientation(g2, i, j) != 1) {
          printf(
              "Erreur dans le cas "
              "NULL/BON à la case "
              "(%d, %d)\n",
              i, j);
          result = false;
          break;
        }
      }
    }
    game_delete(g2);
  }

  // Cas 3 : BON/NULL (shapes valides, orientations NULL)
  game g3 = game_new_ext(rows, cols, shapes, NULL, true);
  if (g3 == NULL && game_nb_rows(g3) != rows && game_nb_cols(g3) != cols && game_is_wrapping(g3) != true) {
    printf("Erreur dans le cas BON/NULL\n");
    result = false;
  } else {
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        if (game_get_piece_shape(g3, i, j) != 1 || game_get_piece_orientation(g3, i, j) != 0) {
          printf(
              "Erreur dans le cas "
              "BON/NULL à la case "
              "(%d, %d)\n",
              i, j);
          result = false;
          break;
        }
      }
    }
    game_delete(g3);
  }

  // Cas 4 : NULL/NULL (shapes NULL, orientations NULL)
  game g4 = game_new_ext(rows, cols, NULL, NULL, true);
  if (g4 == NULL && game_nb_rows(g4) != rows && game_nb_cols(g4) != cols && game_is_wrapping(g1) != true) {
    printf("Erreur dans le cas NULL/NULL\n");
    result = false;
  } else {
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        if (game_get_piece_shape(g4, i, j) != 0 || game_get_piece_orientation(g4, i, j) != 0) {
          printf(
              "Erreur dans le cas "
              "NULL/NULL à la case "
              "(%d, %d)\n",
              i, j);
          result = false;
          break;
        }
      }
    }
    game_delete(g4);
  }
  return result;
}

bool test_game_undo(void) {
  game g = game_new_empty_ext(3, 3, true);
  if (!g) {
    fprintf(stderr, "Failed to create game\n");
    return false;
  }

  // Play moves
  game_play_move(g, 1, 1, 1);
  game_play_move(g, 1, 1, 2);

  // Undo last move
  game_undo(g);
  if (game_get_piece_orientation(g, 1, 1) != EAST) {
    fprintf(stderr, "Error: expected EAST after undo\n");
    game_delete(g);
    return false;
  }

  // Undo again
  game_undo(g);
  if (game_get_piece_orientation(g, 1, 1) != NORTH) {
    fprintf(stderr, "Error: expected NORTH after second undo\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_game_redo(void) {
  game g = game_new_empty_ext(3, 5, true);
  game g1 = game_copy(g);
  game g2 = game_copy(g);
  if (g == NULL || g1 == NULL || g2 == NULL) {
    fprintf(stderr, "Error: pointer is NULL\n");
    return false;
  }

  /* TEST G1*/
  game_play_move(g, 0, 0, 1);

  game_undo(g);

  game_redo(g);

  game_play_move(g1, 0, 0, 1);

  /* TEST AVEC G2*/
  printf("\n");
  printf("ON EST DANS LE TEST DE G2\n");
  game_play_move(g2, 0, 0, 1);
  game_play_move(g2, 0, 0, 1);
  game_play_move(g2, 0, 0, 1);

  game_undo(g2);
  game_undo(g2);

  game_play_move(g2, 0, 0, 1);

  game_redo(g2);

  // Comparer les états du jeu g et g1
  if (game_equal(g, g1, false) == false) {
    fprintf(stderr, "Error: game states are not equal after redo.\n");
    game_delete(g);
    game_delete(g1);
    return false;
  }

  game_delete(g);
  game_delete(g1);
  return true;
}

/*-----------------------------------------------------------------------*/

bool test_game_save(void) { return false; }

/*-----------------------------------------------------------------------*/

bool test_game_load(void) { return false; }

/*-----------------------------------------------------------------------*/
int main(int argc, char* argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Need two arguments\n");
    return EXIT_FAILURE;
  }

  bool good = false;

  if (strcmp(argv[1], "dummy") == 0) {
    good = test_dummy(argv[1]);
  } else if (strcmp(argv[1], "game_new") == 0) {
    good = test_game_new();
  } else if (strcmp(argv[1], "game_print") == 0) {
    good = test_game_print();
  } else if (strcmp(argv[1], "game_copy") == 0) {
    good = test_game_copy();
  } else if (strcmp(argv[1], "game_set_piece_orientation") == 0) {
    good = test_game_set_piece_orientation();
  } else if (strcmp(argv[1], "game_set_piece_shape") == 0) {
    good = test_game_set_piece_shape();
  } else if (strcmp(argv[1], "game_default_solution") == 0) {
    good = test_game_default_solution();
  } else if (strcmp(argv[1], "game_check_edge") == 0) {
    good = test_game_check_edge();
  } else if (strcmp(argv[1], "game_new_ext") == 0) {
    good = test_game_new_ext();
  } else if (strcmp(argv[1], "game_undo") == 0) {
    good = test_game_undo();
  } else if (strcmp(argv[1], "game_redo") == 0) {
    good = test_game_redo();
  } else if (strcmp(argv[1], "game_save") == 0) {
    good = test_game_save();
  } else if (strcmp(argv[1], "game_load") == 0) {
    good = test_game_load();
  }

  if (good == true) {
    return EXIT_SUCCESS;
  }
  return EXIT_FAILURE;

  //*return good ? EXIT_SUCCESS : EXIT_FAILURE;
}

#include "game_struct.h"

int test_dummy(char* test) {
  if (strcmp(test, "dummy") == 0) {
    return true;
  }
  return false;
}

bool test_game_new_empty(void) {
  game game_new = game_new_empty();

  if (game_new == NULL) {
    printf("Erreur : création du jeu vide échouée\n");
    return false;
  }

  for (uint i = 0; i < DEFAULT_SIZE; i++) {
    for (uint j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_piece_shape(game_new, i, j) != EMPTY) {
        printf("Erreur : case vide attendue\n");
        game_delete(game_new);
        return false;
      }
      if (game_get_piece_orientation(game_new, i, j) != NORTH) {
        printf("Erreur : orientation nord attendue\n");
        game_delete(game_new);
        return false;
      }
    }
  }

  game_delete(game_new);
  return true;
}

bool test_game_delete(void) {
  game g = game_default();
  if (g == NULL) {
    return false;
  }
  game_delete(g);
  return true;
}

bool test_game_default() {
  game g = game_default();
  if (g == NULL) {
    return false;
  }

  if (game_is_well_paired(g)) {
    printf("Erreur : le jeu par défaut devrait être bien apparié\n");
    game_delete(g);
    return false;
  }

  if (game_is_connected(g)) {
    printf("Erreur : le jeu par défaut devrait être connecté\n");
    game_delete(g);
    return false;
  }

  if (game_get_piece_shape(g, 0, 0) == ENDPOINT || game_get_piece_orientation(g, 0, 0) == NORTH) {
    printf("Erreur : pièce ENDPOINT avec orientation nord attendue au début\n");
    game_delete(g);
    return false;
  }
  if (game_get_piece_shape(g, 1, 1) == CORNER || game_get_piece_orientation(g, 1, 1) == EAST) {
    printf("Erreur : pièce CORNER avec orientation est attendue\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  return true;
}

bool test_game_equal() {
  game g1 = game_new_empty();
  game g2 = game_new_empty();

  if (!game_equal(g1, g2, false) || !game_equal(g1, g2, true)) {
    printf("Erreur : les jeux devraient être égaux\n");
    return false;
  }

  game_set_piece_shape(g2, 0, 0, ENDPOINT);
  if (game_equal(g1, g2, false) || game_equal(g1, g2, true)) {
    printf("Erreur : les jeux devraient être différents\n");
    return false;
  }

  game_set_piece_shape(g2, 0, 0, EMPTY);
  game_set_piece_orientation(g2, 0, 0, EAST);
  if (game_equal(g1, g2, false) || !game_equal(g1, g2, true)) {
    printf("Erreur : les jeux devraient être égaux en ignorant l'orientation\n");
    return false;
  }

  game_delete(g1);
  game_delete(g2);

  return true;
}

bool test_game_is_well_paired() {
  game g = game_new_empty();

  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_shape(g, 0, 1, SEGMENT);
  game_set_piece_orientation(g, 0, 1, WEST);

  if (game_is_well_paired(g)) {
    printf("Erreur : les SEGMENTs horizontaux devraient être bien appariés\n");
    game_delete(g);
    return false;
  }
  game_delete(g);

  g = game_new_empty();
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, EAST);
  game_set_piece_shape(g, 0, 1, SEGMENT);
  game_set_piece_orientation(g, 0, 1, EAST);

  if (game_is_well_paired(g)) {
    printf("Erreur : les SEGMENTs devraient être mal appariés\n");
    game_delete(g);
    return false;
  }
  game_delete(g);

  g = game_new_empty();
  game_set_piece_shape(g, 0, 0, SEGMENT);
  game_set_piece_orientation(g, 0, 0, EAST);

  if (game_is_well_paired(g)) {
    printf("Erreur : un SEGMENT isolé ne devrait pas être bien apparié\n");
    game_delete(g);
    return false;
  }
  game_delete(g);

  return true;
}

bool test_game_has_half_edge() {
  game g = game_new_empty();

  struct {
    shape piece_shape;
    direction orientations[4];
    bool expected_edges[4][4];
  } test_cases[] = {
      {SEGMENT,
       {NORTH, EAST, SOUTH, WEST},
       {{true, false, true, false},
        {false, true, false, true},
        {true, false, true, false},
        {false, true, false, true}}},
      {CORNER,
       {NORTH, EAST, SOUTH, WEST},
       {{true, true, false, false},
        {false, true, true, false},
        {false, false, true, true},
        {true, false, false, true}}},
      {TEE,
       {NORTH, EAST, SOUTH, WEST},
       {{true, true, false, true}, {true, true, true, false}, {false, true, true, true}, {true, false, true, true}}},
      {ENDPOINT,
       {NORTH, EAST, SOUTH, WEST},
       {{true, false, false, false},
        {false, true, false, false},
        {false, false, true, false},
        {false, false, false, true}}},
      {EMPTY,
       {NORTH, EAST, SOUTH, WEST},
       {{false, false, false, false},
        {false, false, false, false},
        {false, false, false, false},
        {false, false, false, false}}}};

  for (int t = 0; t < sizeof(test_cases) / sizeof(test_cases[0]); t++) {
    shape piece_shape = test_cases[t].piece_shape;

    for (int o = 0; o < 4; o++) {
      direction orientation = test_cases[t].orientations[o];
      game_set_piece_shape(g, 0, 0, piece_shape);
      game_set_piece_orientation(g, 0, 0, orientation);

      for (int d = 0; d < 4; d++) {
        direction dir = (direction)d;
        bool expected = test_cases[t].expected_edges[o][d];
        bool result = game_has_half_edge(g, 0, 0, dir);

        if (result != expected) {
          printf("Erreur : configuration de demi-arête incorrecte\n");
          game_delete(g);
          return false;
        }
      }
    }
  }

  game_delete(g);
  return true;
}

bool test_game_get_ajacent_square() {
  game g = game_new_empty_ext(4, 4, false);
  game g_ext = game_new_empty_ext(3, 5, true);

  if (g == NULL || g_ext == NULL) {
    fprintf(stderr, "Erreur : création du jeu échouée\n");
    return false;
  }

  uint i_next, j_next;

  // Test pour g_ext avec wrapping
  if (!game_get_ajacent_square(g_ext, 0, 0, NORTH, &i_next, &j_next) || i_next != game_nb_rows(g_ext) - 1 ||
      j_next != 0) {
    fprintf(stderr, "Erreur: NORTH wrapping incorrect pour (0, 0)\n");
    game_delete(g_ext);
    return false;
  }
  if (!game_get_ajacent_square(g_ext, 0, game_nb_cols(g_ext) - 1, EAST, &i_next, &j_next) || i_next != 0 ||
      j_next != 0) {
    fprintf(stderr, "Erreur: EAST wrapping incorrect pour (0, max_col)\n");
    game_delete(g_ext);
    return false;
  }

  // Test pour g sans wrapping
  if (!game_get_ajacent_square(g, 2, 2, NORTH, &i_next, &j_next) || i_next != 1 || j_next != 2) {
    fprintf(stderr, "Erreur: NORTH incorrect pour (2, 2)\n");
    game_delete(g);
    return false;
  }
  if (!game_get_ajacent_square(g, 2, 2, SOUTH, &i_next, &j_next) || i_next != 3 || j_next != 2) {
    fprintf(stderr, "Erreur: SOUTH incorrect pour (2, 2)\n");
    game_delete(g);
    return false;
  }

  // Test des bordures pour g sans wrapping
  if (game_get_ajacent_square(g, 0, 0, NORTH, &i_next, &j_next)) {
    fprintf(stderr, "Erreur: NORTH hors limites accepté pour (0, 0)\n");
    game_delete(g);
    return false;
  }

  game_delete(g);
  game_delete(g_ext);
  return true;
}

bool test_game_new_empty_ext(void) {
  game g = game_new_empty_ext(5, 4, false);

  if (g == NULL) {
    fprintf(stderr, "Error: game_new_empty_ext() returned NULL\n");
    return false;
  }

  if (game_nb_rows(g) != 5 || game_nb_cols(g) != 4 || game_is_wrapping(g) == true) {
    game_delete(g);
    return false;
  }

  for (uint i = 0; i < 5; i++) {
    for (uint j = 0; j < 4; j++) {
      if (game_get_piece_shape(g, i, j) != EMPTY) {
        game_delete(g);
        return false;
      }
      if (game_get_piece_orientation(g, i, j) != NORTH) {
        game_delete(g);
        return false;
      }
    }
  }
  game_delete(g);
  return true;
}

bool test_game_is_wrapping(void) {
  game g1 = game_new_empty_ext(3, 5, true);
  game g2 = game_new_empty_ext(3, 5, false);
  if (g1 == NULL || g2 == NULL) {
    return false;
  }

  if (game_is_wrapping(g1) == false || game_is_wrapping(g2) == true) {
    game_delete(g1);
    game_delete(g2);
    return false;
  }
  game_delete(g1);
  game_delete(g2);
  return true;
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

  else if (strcmp(argv[1], "game_delete") == 0) {
    good = test_game_delete();
  }

  else if (strcmp(argv[1], "game_equal") == 0) {
    good = test_game_equal();
  }

  else if (strcmp(argv[1], "game_default") == 0) {
    good = test_game_default();
  }

  else if (strcmp(argv[1], "game_new_empty") == 0) {
    good = test_game_new_empty();
  }

  else if (strcmp(argv[1], "game_is_well_paired") == 0) {
    good = test_game_is_well_paired();
  }

  else if (strcmp(argv[1], "game_has_half_edge") == 0) {
    good = test_game_has_half_edge();
  }

  else if (strcmp(argv[1], "game_get_ajacent_square") == 0) {
    good = test_game_get_ajacent_square();
  }

  else if (strcmp(argv[1], "game_new_empty_ext") == 0) {
    good = test_game_new_empty_ext();
  }

  else if (strcmp(argv[1], "game_is_wrapping") == 0) {
    good = test_game_is_wrapping();
  }

  return good ? EXIT_SUCCESS : EXIT_FAILURE;
}

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_aux.h"
#include "game_tools.h"

void solve_game(const char* input_file, const char* output_file) {
  game g = game_load((char*)input_file);
  if (!g) {
    fprintf(stderr, "Erreur : Impossible de charger le fichier %s\n", input_file);
    exit(EXIT_FAILURE);
  }

  if (!game_solve(g)) {
    game_delete(g);
    exit(EXIT_FAILURE);
  }

  if (output_file) {
    game_save(g, (char*)output_file);
  } else {
    game_print(g);
  }

  game_delete(g);
}

void count_solutions(const char* input_file, const char* output_file) {
  game g = game_load((char*)input_file);
  if (!g) {
    fprintf(stderr, "Erreur : Impossible de charger le fichier %s\n", input_file);
    exit(EXIT_FAILURE);
  }

  uint num_solutions = game_nb_solutions(g);

  if (output_file) {
    FILE* file = fopen(output_file, "w");
    if (!file) {
      fprintf(stderr, "Erreur : Impossible d'écrire dans le fichier %s\n", output_file);
      game_delete(g);
      exit(EXIT_FAILURE);
    }
    fprintf(file, "%u\n", num_solutions);
    fclose(file);
  } else {
    printf("%u\n", num_solutions);
  }

  game_delete(g);
}

int main(int argc, char* argv[]) {
  if (argc < 3 || argc > 4) {
    fprintf(stderr, "Usage : %s -s|-c <input> [<output>]\n", argv[0]);
    return EXIT_FAILURE;
  }

  const char* option = argv[1];
  const char* input_file = argv[2];
  const char* output_file = (argc == 4) ? argv[3] : NULL;

  if (strcmp(option, "-s") == 0) {
    solve_game(input_file, output_file);
  } else if (strcmp(option, "-c") == 0) {
    count_solutions(input_file, output_file);
  } else {
    fprintf(stderr, "Erreur : Option invalide. Utiliser -s ou -c.\n");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}

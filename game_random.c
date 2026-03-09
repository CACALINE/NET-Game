#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_aux.h"
#include "game_tools.h"

// Fonction pour mélanger le jeu (si nécessaire)
void shuffle_game(game g) {
  // Implémentation pour mélanger le jeu, si nécessaire
  // Cela dépendra de la logique de votre jeu et de la fonction de mélange
}

int main(int argc, char* argv[]) {
  // Vérification du nombre d'arguments
  if (argc < 7 || argc > 8) {
    fprintf(stderr,
            "Usage: ./game_random <nb_rows> <nb_cols> <wrapping> <nb_empty> <nb_extra> <shuffle> [<filename>]\n");
    return EXIT_FAILURE;
  }

  // Lecture des arguments
  int nb_rows = atoi(argv[1]);
  int nb_cols = atoi(argv[2]);
  int wrapping = atoi(argv[3]);
  int nb_empty = atoi(argv[4]);
  int nb_extra = atoi(argv[5]);
  int shuffle = atoi(argv[6]);

  // Appel à la fonction game_random()
  game g = game_random(nb_rows, nb_cols, wrapping, nb_empty, nb_extra);

  // Mélanger le jeu si l'option shuffle est activée
  if (shuffle) {
    shuffle_game(g);
  }

  // Afficher le jeu
  game_print(g);

  // Sauvegarder le jeu dans un fichier si un nom de fichier est passé en argument
  if (argc == 8) {
    char* filename = argv[7];
    game_save(g, filename);
  }

  // Libérer la mémoire allouée
  game_delete(g);

  return EXIT_SUCCESS;
}

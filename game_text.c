#include "game_struct.h"

int main(int argc, char* argv[]) {
  game g = game_default();

  if (argc > 1) {
    g = game_load(argv[1]);
    if (g == NULL) {
      printf("Failed to load the game.\n");
      return EXIT_FAILURE;
    }
  }

  while (game_won(g) == false) {
    game_print(g);
    printf("\n");

    char c;
    scanf(" %c", &c);

    if (c == 'h') {
      printf("\n");
      printf("Press 'c' <i> <j> to rotate piece clockwise in square (i, j)\n");
      printf("Press 'a' <i> <j> to rotate piece anti-clockwise in square (i, j)\n");
      printf("Press 'r' to shuffle game\n");
      printf("Press 'z' to undo\n");
      printf("Press 'y' to redo\n");
      printf("Press 'x' to reset all orientations to NORTH\n");
      printf("Press 's' to save\n");
      printf("Press 'l' to load\n");
      printf("Press 'q' to quit\n");
      printf("\n");
    } else if (c == 's') {
      char filename[100];
      scanf("%s", filename);
      if (filename[0] == '\0') {
        printf("No filename provided.\n");
      } else {
        game_save(g, filename);
        printf("Game saved\n");
      }
    } else if (c == 'l') {
      char filename[100];
      scanf("%s", filename);
      if (filename[0] == '\0') {
        printf("No filename provided.\n");
      } else {
        g = game_load(filename);
        if (g == NULL) {
          printf("Failed to load the game.\n");
          return EXIT_FAILURE;
        }
        printf("Game loaded\n");
      }
    } else if (c == 'r') {
      game_shuffle_orientation(g);
    } else if (c == 'z') {
      game_undo(g);
    } else if (c == 'y') {
      game_redo(g);
    } else if (c == 'x') {
      game_reset_orientation(g);
    } else if (c == 'q') {
      return EXIT_SUCCESS;
    } else if (c == 'c' || c == 'a') {
      int i, j;
      scanf("%d %d", &i, &j);
      if (c == 'c') {
        game_play_move(g, i, j, 1);
      }
      if (c == 'a') {
        game_play_move(g, i, j, -1);
      }
    }
  }

  game_print(g);
  printf("Congratulation !\n");
  return EXIT_SUCCESS;
}

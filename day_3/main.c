#include <stdio.h>

// length of the biggest test + 1 (not optimized for smaller test cases but
// that's not the point)
#define SIZE 142

int get_all_squares_from(int line, int index, char array[SIZE][SIZE + 1],
                         int rotation_enabled) {
  int total = 0;

  for (int row = line; row < SIZE; row++) {
    for (int col = index + 1; col < SIZE; col++) {
      if (array[row][col] != '#' || (line + col - index) > SIZE - 1)
        continue;
      if ((line + (col - index)) >= 0 && (line + (col - index)) < SIZE &&
          (index - (row - line)) >= 0 && (index - (row - line)) < SIZE &&
          (row + (col - index)) >= 0 && (row + (col - index)) < SIZE &&
          (col - (row - line)) >= 0 && (col - (row - line)) < SIZE) {
        if (array[line + (col - index)][index - (row - line)] == '#' &&
            array[row + (col - index)][col - (row - line)] == '#')
          total++;
      }
    }
    if (!rotation_enabled)
      break;
  }
  return total;
}

int main() {
  FILE *fp;
  char buffer[SIZE][SIZE + 1], placeholder;
  int line = 0, i = 0, total = 0;

  fp = fopen("input.txt", "r");
  while ((placeholder = fgetc(fp)) != EOF) {
    if (placeholder == '\n') {
      buffer[line][i] = '\0';
      line++;
      i = 0;
    } else {
      buffer[line][i] = placeholder;
      i++;
    }
  }

  for (int line = 0; line < SIZE - 1; line++) {
    for (int i = 0; i < SIZE; i++) {
      if (buffer[line][i] != '#')
        continue;

      total += get_all_squares_from(line, i, buffer, 0);
    }
  }

  printf("%d\n", total);
  return 0;
}

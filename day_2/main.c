#include <stdio.h>
#include <stdlib.h>

#define SIZE 100
#define OPTS_LEN 6

typedef struct {
  int r;
  int o;
  int y;
  int g;
  int b;
  int v;
} opt_count;

int opttoi(char opt) {
  switch (opt) {
  // roygbv
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  default:
    return 0;
  }
}

int get_farthest_from(char *opts, int current_pos) {
  int weights[] = {0, 0, 0, 0, 0, 0};
  for (int j = 0; j < OPTS_LEN; j++) {
    if (opts[j] != '_') {
      weights[j] = current_pos == j
                       ? 6
                       : (opttoi(opts[j]) - current_pos + OPTS_LEN) % OPTS_LEN;
    }
  }
  int biggest_index = 0;
  for (int j = 0; j < OPTS_LEN; j++) {
    if (weights[j] > weights[biggest_index])
      biggest_index = j;
  }

  return biggest_index;
}

int not_done(char *opts) {
  for (int i = 0; i < OPTS_LEN; i++) {
    if (opts[i] != '_')
      return 1;
  }
  return 0;
}

void part2(FILE *fp) {
  char buffer[SIZE];
  // char *str = (char *)malloc(sizeof(char) * SIZE + 1);
  int count[] = {0, 0, 0, 0, 0, 0};
  char opts[] = "roygbv";
  // int final_size = 0;
  int sum = 0;

  while (fgets(buffer, SIZE, fp) != NULL) {
    for (int i = 0; i < SIZE; i++) {
      if (buffer[i] == EOF || buffer[i] == 0)
        break;
      if (buffer[i] == '\n')
        continue;

      // str[final_size] = buffer[i];
      count[opttoi(buffer[i])]++;
      // final_size++;
      // if (final_size % SIZE == 0)
      // str = realloc(str, final_size + SIZE);
    }
  }

  // Ignore nonpresent opts
  for (int i = 0; i < OPTS_LEN; i++) {
    if (count[i] == 0)
      opts[i] = '_';
  }

  // roygbv
  // r__gbv
  int current_pos = 0;
  while (not_done(opts)) {
    int farthest_index = get_farthest_from(opts, current_pos);

    if (current_pos == farthest_index) {
      sum += 6 * (count[farthest_index]);
    } else {
      sum += (farthest_index - current_pos + OPTS_LEN) % OPTS_LEN;
      sum += 6 * (count[farthest_index] - 1);
    }
    current_pos = farthest_index;
    opts[current_pos] = '_';
  }

  printf("%d\n", sum);

  //
  // str[final_size] = '\0';
  // rvvvbg
  // printf("%s\n", str);
}

void part1(FILE *fp) {
  char buffer[SIZE + 1];
  char current_pos = 'r';
  int total = 0;

  // [0, 1, 2, 3, 4]
  // 3 - 2 % 5 => 1
  // 2 - 3 % 5 => 4
  // 0 - 4 % 5 => 1

  while (fgets(buffer, SIZE, fp) != NULL) {
    for (int i = 0; i < SIZE; i++) {
      if (buffer[i] == EOF || buffer[i] == 0)
        break;
      if (buffer[i] == '\n')
        continue;

      if (buffer[i] == current_pos)
        total += OPTS_LEN;
      else {
        // printf("%d (%c) - %d (%c) = %d\n", opttoi(buffer[i]), buffer[i],
        // opttoi(current_pos), current_pos, (opttoi(buffer[i]) -
        // opttoi(current_pos)+OPTS_LEN)%OPTS_LEN);
        total +=
            (opttoi(buffer[i]) - opttoi(current_pos) + OPTS_LEN) % OPTS_LEN;
        current_pos = buffer[i];
      }
    }
  }

  printf("%d\n", total);
}

int main() {
  FILE *fp;

  fp = fopen("input.txt", "r");

  part2(fp);
  return 0;
}

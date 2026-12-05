// I'm not proud of this solution but it gets the job done...

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10
#define OPTS_LEN 6

typedef struct {
  int size;
  char *conf;
} config;

char letters[OPTS_LEN] = "roygbv";

void reset_buffer(char buffer[SIZE]) {
  for (int i = 0; i < SIZE; i++)
    buffer[i] = '?';
}

// compares the the generated (and smaller) string to the original with
// placeholders. Can also be used to check if a length is even viable and
// potentially fill in some placeholders while checking.
int is_valid(int len, char generated[SIZE], char original[SIZE]) {
  char temp[SIZE];
  strncpy(temp, generated, SIZE);
  for (int i = 0; i < SIZE; i++) {
    if (temp[len != 0 ? i % len : 0] != '?' && original[i] != '?' &&
        temp[len != 0 ? i % len : 0] != original[i])
      return 0;
    // code bellow to avoid cases where ex: len = 2 return true in: o??v???y??
    // finding out that you have to popular a placeholder for a len to be valid
    if (temp[len != 0 ? i % len : 0] == '?' && original[i] != '?')
      temp[len != 0 ? i % len : 0] = original[i];
  }
  strncpy(generated, temp, SIZE);
  return 1;
}

int fill_first_empty(int start, int len, char p[SIZE], char original[SIZE]) {
  int opt_index = 0;
  for (int i = start; i < len; i++) {
    if (p[i] != '?')
      continue;
    while (opt_index < OPTS_LEN) {
      p[i] = letters[opt_index];
      fill_first_empty(i + 1, len, p, original);
      if (is_valid(len, p, original)) {
        return 1;
      }
      opt_index++;
    }
  }
  return is_valid(len, p, original);
}

config choose_config(char buffer[SIZE]) {
  char *p = malloc(sizeof(char) * SIZE);
  strncpy(p, buffer, SIZE);
  config conf = {.conf = p, .size = 0};

  for (int i = 0; i < SIZE; i++) {
    // is_valid only mutates when retruning true
    // basically comparint buffer to itself but smart filling p
    // when is_valid => true
    if (!is_valid(i, p, buffer))
      continue;

    // at this point is_valid might've filled in some spots already
    // gotta fill in the rest
    if (fill_first_empty(0, i, p, buffer)) {
      conf.conf = p;
      conf.size = i;
      break;
    }
  }
  return conf;
}

int main() {
  FILE *fp;
  // not storing the \0 because i know the length won't change
  char buffer[SIZE], c;
  int i = 0, total = 0;
  reset_buffer(buffer); // filling it w/ '?' as initial state

  fp = fopen("input.txt", "r");
  config conf;
  while ((c = fgetc(fp)) != EOF) {
    if (c == '\n') { // will 100% happen before `i` reaches SIZE
      if (i == 0)
        break;
      conf = choose_config(buffer);
      total += conf.size == 0 ? 1 : conf.size;
      free(conf.conf);
      reset_buffer(buffer);
      i = 0;
      continue;
    }
    buffer[i] = c;
    i++;
  }

  printf("%d\n", total);
  return 0;
}

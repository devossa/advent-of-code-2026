// I'm not proud of this either...

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OPTS_LEN 6

char letters[OPTS_LEN] = "roygbv";

// compares the the generated (and smaller) string to the original with
// placeholders. Can also be used to check if a length is even viable and
// potentially fill in some placeholders while checking.
int is_valid(int size, int length, char *generated, char *original) {
  char temp[length];
  strncpy(temp, generated, length);
  for (int i = 0; i < length; i++) {
    if (temp[size != 0 ? i % size : 0] != '?' && original[i] != '?' &&
        temp[size != 0 ? i % size : 0] != original[i])
      return 0;
    // code bellow to avoid cases where ex: size = 2 return true in: o??v???y??
    // finding out that you have to popular a placeholder for a size to be valid
    if (temp[size != 0 ? i % size : 0] == '?' && original[i] != '?')
      temp[size != 0 ? i % size : 0] = original[i];
  }
  strncpy(generated, temp, length);
  return 1;
}

int fill_first_empty(int start, int end, int length, char *p, char *original) {
  int opt_index = 0;
  for (int i = start; i < end; i++) {
    if (p[i] != '?')
      continue;
    while (opt_index < OPTS_LEN) {
      p[i] = letters[opt_index];
      fill_first_empty(i + 1, end, length, p, original);
      if (is_valid(end, length, p, original)) {
        return 1;
      }
      opt_index++;
    }
  }
  return is_valid(end, length, p, original);
}

int get_valid_size(char *buffer, int len) {
  int valid_size=0;

  for (int i = 0; i < len; i++) {
    // is_valid only mutates when retruning true
    // basically comparint buffer to itself but smart filling p
    // when is_valid => true
    if (!is_valid(i, len, buffer, buffer))
      continue;

    // at this point is_valid might've filled in some spots already
    // gotta fill in the rest
    if (fill_first_empty(0, i, len, buffer, buffer)) {
      valid_size = i;
      break;
    }
  }
  return valid_size;
}

int main() {
  FILE *fp;
  // not storing the \0 because i know the length won't change
  char c;
  char *instructions = (char*)malloc(sizeof(char)*100);
  int len = 0, total = 0;

  fp = fopen("input.txt", "r");
  while ((c = fgetc(fp)) != EOF) {
    if (c == '\n')
      continue;
    instructions[len] = c;
    len++;
    if (len%100==0) {
        // i know i should check if it got reallocated or not
        // if it didn't, let it just crash xP
        instructions = realloc(instructions, sizeof(char)*(len+100));
    }
  }
  total = get_valid_size(instructions, len);
  free(instructions);
  printf("%d\n", total);
  return 0;
}

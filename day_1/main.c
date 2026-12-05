#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int item;
  int count;
} elem;

typedef struct {
  int index;
  int count;
} elemIndex;

int in_array(int itm, elem *array, int len) {
  for (int i = 0; i < len; i++) {
    if (array[i].item == itm)
      return i;
  }
  return -1;
}

int main() {
  FILE *fp;
  char buffer[4];
  int i = 0, size = 101;
  elem *elements = (elem *)malloc(sizeof(elem) * size);
  buffer[3] = '\0';

  fp = fopen("example.txt", "r");

  while (fgets(buffer, 4, fp) != NULL) {
    if (buffer[0] == '\n')
      continue;
    int index = in_array(atoi(buffer), elements, size);
    if (index >= 0) {
      elements[index].count++;
    } else {
      elements[i].item = atoi(buffer);
      elements[i].count = 1;
      i++;
    }
    if (i % 100 == 0) {
      size += 100;
      elements = realloc(elements, sizeof(elem) * size);
    }
  }

  elemIndex indexes[3];
  indexes[0].index = 0;
  indexes[0].count = elements[0].count;
  indexes[1].index = 0;
  indexes[1].count = elements[0].count;
  indexes[2].index = 0;
  indexes[2].count = elements[0].count;

  // Get top 3
  // for (int j = 0; j < i; j++) {
  //   if (elements[j].count > indexes[0].count) {
  //     indexes[2].index = indexes[1].index;
  //     indexes[2].count = indexes[1].count;
  //     indexes[1].index = indexes[0].index;
  //     indexes[1].count = indexes[0].count;
  //     indexes[0].index = j;
  //     indexes[0].count = elements[j].count;
  //   } else if (elements[j].count > indexes[1].count) {
  //     indexes[2].index = indexes[1].index;
  //     indexes[2].count = indexes[1].count;
  //     indexes[1].index = j;
  //     indexes[1].count = elements[j].count;
  //   } else if (elements[j].count > indexes[2].count) {
  //     indexes[2].index = j;
  //     indexes[2].count = elements[j].count;
  //   }
  // }

  // Get bottom 3
  for (int j = 0; j < i; j++) {
    if (elements[j].count < indexes[0].count) {
      indexes[2].index = indexes[1].index;
      indexes[2].count = indexes[1].count;
      indexes[1].index = indexes[0].index;
      indexes[1].count = indexes[0].count;
      indexes[0].index = j;
      indexes[0].count = elements[j].count;
    } else if (elements[j].count < indexes[1].count) {
      indexes[2].index = indexes[1].index;
      indexes[2].count = indexes[1].count;
      indexes[1].index = j;
      indexes[1].count = elements[j].count;
    } else if (elements[j].count < indexes[2].count) {
      indexes[2].index = j;
      indexes[2].count = elements[j].count;
    }
  }
  printf("bottom 3: %d, %d, %d\n", elements[indexes[0].index].item, elements[indexes[1].index].item, elements[indexes[2].index].item);
  printf("1x2x3= %d\n", elements[indexes[0].index].item*elements[indexes[1].index].item*elements[indexes[2].index].item);
  free(elements);

  return 0;
}

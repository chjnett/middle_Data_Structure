#include "arrlist.h"
#include <stdio.h>
#include <stdlib.h>

void init_list(arrlist_t *listp, int sz) { listp->size = sz; }

void input_list(arrlist_t *listp) {
  for (int i = 0; i < listp->size; ++i) {
    listp->array[i] = get_next();
  }
}

void print_list(arrlist_t *listp) {
  for (int i = 0; i < listp->size; ++i) {
    printf("%s ", str(listp->array[i]));
  }
  printf("\n");
}

void add_list(arrlist_t *listp, elem_t e) { listp->array[listp->size++] = e; }

int find(arrlist_t *listp, elem_t e) {
  for (int i = 0; i < listp->size; i++) {
    // 추상화된 compare 함수 호출
    if (compare(listp->array[i], e) == 0)
      return i;
  }
  return -1;
}

elem_t get_at(arrlist_t *listp, int index) { return listp->array[index]; }
int len(arrlist_t *listp) { return listp->size; }

void free_list(arrlist_t *listp) {
  for (int i = 0; i < listp->size; i++) {
    free_elem(listp->array[i]);
  }
  listp->size = 0;
}

#ifndef _ARRLIST_H_
#define _ARRLIST_H_

#include "elem.h"

typedef struct {
  elem_t array[100];
  int size;
} arrlist_t;

void init_list(arrlist_t *listp, int sz);
void input_list(arrlist_t *listp);
void print_list(arrlist_t *listp);
void add_list(arrlist_t *listp, elem_t e);
int find(arrlist_t *listp, elem_t e);
elem_t get_at(arrlist_t *listp, int index);
int len(arrlist_t *listp);
void free_list(arrlist_t *listp);

#endif

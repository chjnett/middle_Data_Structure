#ifndef _ELEM_H_
#define _ELEM_H_

typedef struct xy {
  int n;
  int r;
  int c;
} coord;

typedef coord *elem_t;

char *str(elem_t e);
elem_t get_next();
void free_elem(elem_t e);
int compare(elem_t lhs, elem_t rhs);

#endif

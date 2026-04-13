#include "stack.h"
#include <stdio.h>

void init_stack(Stack *s) { s->top = 0; }

int is_empty(Stack *s) { return (s->top == 0); }

int is_full(Stack *s) { return (s->top == MAX_STACK_SIZE); }

void push(Stack *s, elem_t e) {
  if (is_full(s))
    return;
  s->data[(s->top)++] = e;
}

elem_t pop(Stack *s) {
  if (is_empty(s)) {
    elem_t err = {-1, -1};
    return err;
  }
  return s->data[--(s->top)];
}

elem_t peek(Stack *s) {
  if (is_empty(s)) {
    elem_t err = {-1, -1};
    return err;
  }
  return s->data[s->top - 1];
}

void print_stack(Stack *s) {
  for (int i = 0; i < s->top; i++)
    printf("%s ", str(s->data[i]));
  printf("\n");
}

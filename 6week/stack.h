#ifndef STACK_H
#define STACK_H

#include "elem.h"
#define MAX_STACK_SIZE 100

typedef struct {
  elem_t data[MAX_STACK_SIZE];
  int top;
} Stack;

void init_stack(Stack *s);
int is_empty(Stack *s);
int is_full(Stack *s);
void push(Stack *s, elem_t e);
elem_t pop(Stack *s);
elem_t peek(Stack *s);
void print_stack(Stack *s);

#endif

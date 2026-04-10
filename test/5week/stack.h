#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include <stdlib.h>

// 실수 계산 스택
typedef double elem_t;

typedef struct {
  elem_t *data;
  int capacity;
  int top;
} Stack;

void init_stack(Stack *s);
int is_empty(Stack *s);
int is_full(Stack *s);
void push(Stack *s, elem_t item);
elem_t pop(Stack *s);
void print_stack(Stack *s);

#endif

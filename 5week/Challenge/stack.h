#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include <stdlib.h>

// 도전 과제: 문자열 결합을 위해 char* 타입 사용
typedef char* elem_t; 

typedef struct {
    elem_t *data;    // 동적 배열 포인터 [cite: 979, 982]
    int capacity;    // 현재 스택 용량 [cite: 980, 983]
    int top;         // 스택 상단 인덱스 [cite: 981]
} Stack;

void init_stack(Stack *s);
int is_empty(Stack *s);
int is_full(Stack *s);
void push(Stack *s, elem_t item);
elem_t pop(Stack *s);
void print_stack(Stack *s);

#endif

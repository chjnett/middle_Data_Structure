#include "stack.h"

void init_stack(Stack *s) {
  s->capacity = 16;
  s->data = (elem_t *)malloc(s->capacity * sizeof(elem_t));
  s->top = 0;
}

int is_empty(Stack *s) { return (s->top == 0); }

int is_full(Stack *s) { return (s->top == s->capacity); }

void push(Stack *s, elem_t item) {
  // TODO: (1) 스택이 가득 찼다면(is_full) s->capacity를 2배로 확장하고
  // realloc 함수를 사용해 s->data 메모리 블록을 재할당하세요.

  // 확장되었다면 데이터를 저장하고 top을 1 증가
  s->data[(s->top)++] = item;
}

elem_t pop(Stack *s) {
  if (is_empty(s)) {
    fprintf(stderr, "Error: Stack Empty\n");
    exit(1);
  }
  // TODO: (2) 스택의 top을 감소시키고 그 위치에 있던 값을 반환하세요.
  // 힌트: 전위 감소 연산자(--)를 활용
  return 0.0; // 수정하세요
}

void print_stack(Stack *s) {
  for (int i = 0; i < s->top; i++) {
    printf("%6.2f ", (double)s->data[i]);
  }
  printf("\n");
}

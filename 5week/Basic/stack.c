#include "stack.h"

// 스택 초기화: 초기 용량을 16으로 설정하고 메모리 할당
void init_stack(Stack *s) {
  s->capacity = 16;
  s->data = (elem_t *)malloc(s->capacity * sizeof(elem_t));
  s->top = 0;
}

// 스택이 비어있는지 검사 (top이 0이면 비어있음)
int is_empty(Stack *s) { return (s->top == 0); }

// 스택이 가득 찼는지 검사 (top이 capacity와 같으면 가득 참)
int is_full(Stack *s) { return (s->top == s->capacity); }

// 데이터 삽입: 스택이 가득 찼을 경우 realloc을 통해 용량을 2배로 늘림
void push(Stack *s, elem_t item) {
  if (is_full(s)) {
    s->capacity *= 2;
    s->data = (elem_t *)realloc(s->data, s->capacity * sizeof(elem_t));
  }
  s->data[(s->top)++] = item; // 현재 top 위치에 값을 넣고 top 증가
}

// 데이터 삭제 및 반환: LIFO(Last-In First-Out) 원칙에 따라 가장 최근 데이터
// 반환
elem_t pop(Stack *s) {
  if (is_empty(s)) {
    fprintf(stderr, "Error: Stack Empty\n");
    exit(1); // 에러 발생 시 프로그램 종료
  }
  return s->data[--(s->top)]; // top을 먼저 감소시킨 후 해당 위치의 값 반환
}

// 스택 내용 출력: 바닥부터 꼭대기까지의 원소들을 출력
void print_stack(Stack *s) {
  for (int i = 0; i < s->top; i++) {
    printf("%6.2f ", (double)s->data[i]);
  }
  printf("\n");
}

#include "stack.h"
#include <string.h>

// 스택 초기화: 메모리 동적 할당 [cite: 975, 1004]
void init_stack(Stack *s) {
    s->capacity = 16; 
    s->data = (elem_t*)malloc(s->capacity * sizeof(elem_t));
    s->top = 0;
}

// 공백 상태 검사 [cite: 701, 842]
int is_empty(Stack *s) {
    return (s->top == 0);
}

// 포화 상태 검사 [cite: 705, 846]
int is_full(Stack *s) {
    return (s->top == s->capacity);
}

// 데이터 삽입: 포화 시 용량 2배 확장 [cite: 972, 1027, 1061, 1090]
void push(Stack *s, elem_t item) {
    if (is_full(s)) {
        s->capacity *= 2;
        s->data = (elem_t*)realloc(s->data, s->capacity * sizeof(elem_t));
    }
    s->data[(s->top)++] = item;
}

// 데이터 삭제 및 반환 [cite: 661, 862]
elem_t pop(Stack *s) {
    if (is_empty(s)) {
        fprintf(stderr, "Error: Stack Empty\n");
        exit(1);
    }
    return s->data[--(s->top)];
}

// 스택 내용 출력 [cite: 933]
void print_stack(Stack *s) {
    for (int i = 0; i < s->top; i++) {
        printf("%s ", s->data[i]);
    }
    printf("\n");
}

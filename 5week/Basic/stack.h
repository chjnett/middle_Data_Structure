#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include <stdlib.h>

/**
 * [5주차] 스택(Stack) ADT 정의
 * 요소를 동적으로 할당된 배열에 저장하며, 용량이 부족하면 자동으로 확장됨.
 */
typedef double elem_t; // 후위 표기식 계산을 위해 실수(double) 타입 사용

typedef struct {
  elem_t *data; // 데이터를 저장할 동적 배열의 시작 주소
  int capacity; // 현재 할당된 메모리 용량
  int top;      // 가장 최근에 삽입된 요소의 다음 인덱스 (개수와 동일)
} Stack;

// 스택 기본 연산 함수 선언
void init_stack(Stack *s);        // 스택 메모리 할당 및 초기화
int is_empty(Stack *s);           // 스택이 비었는지 확인
int is_full(Stack *s);            // 스택이 가득 찼는지 확인
void push(Stack *s, elem_t item); // 데이터 삽입 (포화 시 자동 확장)
elem_t pop(Stack *s);             // 데이터 삭제 및 반환
void print_stack(Stack *s);       // 현재 스택 내용 출력

#endif

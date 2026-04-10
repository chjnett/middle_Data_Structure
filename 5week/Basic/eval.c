/**
 * [5주차 기본] 후위 표기식(Postfix) 계산 프로그램
 * 알고리즘:
 * 1. 피연산자(숫자)를 만나면 스택에 push
 * 2. 연산자를 만나면 스택에서 피연산자 2개를 pop하여 계산 후 결과를 다시 push
 */
#include "stack.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

elem_t eval() {
  Stack s;
  init_stack(&s);
  char token[100];
  elem_t lhs, rhs;

  // "end"가 입력될 때까지 토큰을 하나씩 처리
  while (scanf("%s", token) == 1 && strcmp(token, "end") != 0) {
    // 토큰이 숫자인 경우 (음수 고려: 첫 글자가 '-'이고 두 번째가 숫자인 경우
    // 포함)
    if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
      push(&s, atof(token)); // 문자열을 실수로 변환하여 스택에 push
    }
    // 토큰이 연산자인 경우
    else {
      rhs = pop(&s); // 두 번째 피연산자
      lhs = pop(&s); // 첫 번째 피연산자
      if (token[0] == '+')
        push(&s, lhs + rhs);
      else if (token[0] == '-')
        push(&s, lhs - rhs);
      else if (token[0] == '*')
        push(&s, lhs * rhs);
      else if (token[0] == '/')
        push(&s, lhs / rhs);
    }
    printf("%-5s [stack] ", token);
    print_stack(&s); // 매 단계마다 스택 상태 확인
  }
  return pop(&s); // 최종 계산 결과 반환
}

int main() {
  printf("Postfix 수식을 입력하세요 (예: 1 2 + 3 *, 종료: end):\n>> ");
  elem_t res = eval();
  printf("결과 = %6.2f\n", res);
  return 0;
}

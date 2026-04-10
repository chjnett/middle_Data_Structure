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

  while (scanf("%s", token) == 1 && strcmp(token, "end") != 0) {
    if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
      push(&s, atof(token)); // 숫자는 일단 푸시
    } else {
      // 연산자를 만났습니다. 계산을 수행할 차례입니다!
      // TODO: (3) 스택에서 연산 값을 pop하여 2개 꺼내세요.
      // 주의: 먼저 뽑혀 나오는 것이 rhs(오른쪽) 이고 나중에 나오는 것이
      // lhs(왼쪽) 입니다.

      // TODO: (4) token[0] 문자에 따라 (+, -, *, /) lhs와 rhs를 계산하고 다시
      // 푸시(push)하세요.
    }
    printf("%-5s [stack] ", token);
    print_stack(&s);
  }
  return pop(&s);
}

int main() {
  printf("Postfix 수식을 입력하세요 (예: 1 2 + 3 *, 종료: end):\n>> ");
  elem_t res = eval();
  printf("결과 = %6.2f\n", res);
  return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "stack.h"

void convert() {
    Stack s;
    init_stack(&s);
    char token[100];
    char *lhs, *rhs, *buf;

    while (scanf("%s", token) == 1 && strcmp(token, "end") != 0) {
        // 토큰이 숫자인 경우 [cite: 1469, 1537]
        if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
            push(&s, strdup(token)); 
        } 
        // 토큰이 연산자인 경우 [cite: 1472, 1540]
        else {
            rhs = pop(&s); // 오른쪽 피연산자 [cite: 1541, 1557]
            lhs = pop(&s); // 왼쪽 피연산자 [cite: 1542, 1558]
            
            // 괄호를 포함하여 중위표기식으로 결합 [cite: 1647]
            buf = (char*)malloc(strlen(lhs) + strlen(rhs) + 10);
            sprintf(buf, "(%s %s %s)", lhs, token, rhs);
            
            free(lhs); 
            free(rhs);
            push(&s, buf);
        }
        printf("%-5s [stack] ", token);
        print_stack(&s);
    }
    
    if (!is_empty(&s)) {
        char* result = pop(&s);
        printf("Infix 변환 결과: %s\n", result);
        free(result);
    }
}

int main() {
    printf("Postfix 수식을 입력하세요 (종료: end):\n>> ");
    convert();
    return 0;
}

#define _CRT_SECURE_NO_WARNINGS
#include "elem.h"
#include <stdio.h>
#include <stdlib.h>

char *str(elem_t e) {
  static char token[20];
  sprintf(token, "%d(%2d %2d)", e->n, e->r, e->c);
  return token;
}

elem_t get_next() {
  elem_t e = (elem_t)malloc(sizeof(coord));
  if (e == NULL)
    return NULL;
  if (scanf("%d %d %d", &e->n, &e->r, &e->c) != 3) {
    free(e);
    return NULL;
  }
  return e;
}

void free_elem(elem_t e) {
  if (e != NULL)
    free(e);
}

int compare(elem_t lhs, elem_t rhs) {
  // TODO: (1) lhs와 rhs의 행(r)을 우선 정렬 비교하고, 같다면 열(c)로
  // 비교하세요. 반환 규칙: lhs가 크면 1, 같으면 0, rhs가 크면 -1 (이 뼈대
  // 코드에는 현재 0으로 고정되어 같은 것으로 인식됩니다)

  return 0; // 수정하세요
}

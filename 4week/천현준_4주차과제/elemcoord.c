/**
 * 파일명: elemcoord.c
 * 용도: 좌표(coord) 타입에 대한 구체적인 기능 구현
 * 4주차의 핵심은 '데이터 추상화'로, 리스트는 elem_t가 무엇인지 몰라도 동작하게
 * 설계됨.
 */
#define _CRT_SECURE_NO_WARNINGS
#include "elem.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 요소를 "번호(행 열)" 형태의 문자열로 변환하여 반환 (출력용)
char *str(elem_t e) {
  static char token[20];
  sprintf(token, "%d(%2d %2d)", e->n, e->r, e->c);
  return token;
}

// 사용자로부터 n, r, c 값을 입력받아 복합 구조체 메모리를 할당하고 주소 반환
elem_t get_next() {
  elem_t e = (elem_t)malloc(sizeof(coord));
  if (e == NULL)
    return NULL;

  // 좌표의 번호(n), 행(r), 열(c) 순으로 입력받음
  //scanf의 반환값은 성공횟수임
  //3을 반환하지 못하면 free를 통해서 해제
  if (scanf("%d %d %d", &e->n, &e->r, &e->c) != 3) {
    free(e);
    return NULL;
  }
  return e;
}

// 동적 할당된 좌표 객체의 메모리를 안전하게 해제
void free_elem(elem_t e) {
  if (e != NULL) {
    free(e);
  }
}

/**
 * 두 좌표를 비교하는 함수 (중복 제거 및 정렬 시 사용)
 * 기준: 행(r)이 다르면 행 비교, 행이 같으면 열(c) 비교
 * 반환값: lhs > rhs (1), lhs == rhs (0), lhs < rhs (-1)
 */
int compare(elem_t lhs, elem_t rhs) {
  if (lhs->r > rhs->r)
    return 1;
  if (lhs->r < rhs->r)
    return -1;
  if (lhs->c > rhs->c)
    return 1;
  if (lhs->c < rhs->c)
    return -1;
  return 0; // 모든 위치 정보가 일치함
}

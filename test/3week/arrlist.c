#include "arrlist.h"
#include <stdio.h>
#include <stdlib.h>

void init_list(arrlist_t *listp, int sz) { listp->size = sz; }

void print_list(arrlist_t *listp) {
  for (int i = 0; i < listp->size; i++) {
    printf("%d, ", listp->array[i]);
  }
  printf("\n");
}

void input_list(arrlist_t *listp) {
  for (int i = 0; i < listp->size; i++) {
    listp->array[i] = rand() % 20;
  }
}

void add_list(arrlist_t *listp, int e) {
  // TODO: 배열의 가장 끝부분(현재 size 위치)에 요소 e를 저장하고 size 크기를 1
  // 올리세요.
}

int find(arrlist_t *listp, int e) {
  // TODO: for문을 순회하며 찾는 값 e가 있다면 그 인덱스를 반환하세요.
  // 배열 끝까지 다 돌았는데 못 찾으면 배열 바깥의 숫자인 -1을 반환하세요.

  return -1; // 수정하세요
}

int get_at(arrlist_t *listp, int index) { return listp->array[index]; }

int len(arrlist_t *listp) { return listp->size; }

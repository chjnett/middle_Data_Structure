#define _CRT_SECURE_NO_WARNINGS
#include "arrlist.h"
#include <stdio.h>

void list_to_set(arrlist_t *listp, arrlist_t *setp) {
  for (int i = 0; i < len(listp); i++) {
    elem_t e = get_at(listp, i);
    if (find(setp, e) == -1) {
      add_list(setp, e);
    }
  }
}

void show_status(arrlist_t *listp) {
  if (len(listp) == 0)
    return;
  int min_r = 9, max_r = 0, min_c = 9, max_c = 0;
  for (int i = 0; i < len(listp); i++) {
    elem_t e = get_at(listp, i);
    if (e->r < min_r)
      min_r = e->r;
    if (e->r > max_r)
      max_r = e->r;
    if (e->c < min_c)
      min_c = e->c;
    if (e->c > max_c)
      max_c = e->c;
  }
  printf(">> 좌표범위 행 %d~%d, 열 %d~%d (총 %d개)\n", min_r, max_r, min_c,
         max_c, len(listp));
}

void show_board(arrlist_t *listp) {
  char board[10][10];

  // TODO: (2) board의 모든 위치(10x10)를 마침표('.')로 초기화하세요.

  // TODO: (3) listp에 들어있는 요소들의 좌표값(r, c)을 참조하여
  // 보드의 해당 위치를 구조체의 번호(n)를 문자로 바꿔서 찍어주세요.
  // 힌트: 번호를 10으로 나눈 나머지(n % 10)에 '0' 문자를 더해 기록

  printf("  0 1 2 3 4 5 6 7 8 9\n");
  for (int i = 0; i < 10; i++) {
    printf("%d ", i);
    for (int j = 0; j < 10; j++)
      printf("%c ", board[i][j]);
    printf("\n");
  }
}

int main() {
  arrlist_t mylist[3], myset[3];
  for (int i = 0; i < 3; i++) {
    printf("\n[리스트 %d] 요소 5개 입력 (번호 행 열 순서):\n", i + 1);
    init_list(&mylist[i], 5);
    input_list(&mylist[i]);

    init_list(&myset[i], 0);
    list_to_set(&mylist[i], &myset[i]);

    printf("리스트 %d: ", i + 1);
    print_list(&mylist[i]);
    printf("집합 %d:   ", i + 1);
    print_list(&myset[i]);
  }

  int choice;
  printf("\n--- 보드 확인 서비스 ---\n");
  while (1) {
    printf("확인할 집합 번호 입력 (1~3, 종료는 0): ");
    if (scanf("%d", &choice) != 1 || choice == 0)
      break;
    int idx = choice - 1;
    if (idx >= 0 && idx < 3) {
      print_list(&myset[idx]);
      show_status(&myset[idx]);
      show_board(&myset[idx]);
    } else {
      printf("잘못된 번호입니다.\n");
    }
  }
  for (int i = 0; i < 3; i++)
    free_list(&mylist[i]);
  return 0;
}

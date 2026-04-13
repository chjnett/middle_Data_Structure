/**
 * 파일명: main.c
 * 용도: 좌표 리스트를 이용한 집합 변환 및 보드 출력 테스트
 * 4주차 과제: 구조체 포인터를 요소(elem_t)로 사용하여 데이터 추상화 구현
 */
#define _CRT_SECURE_NO_WARNINGS
#include "arrlist.h"
#include <stdio.h>
#include <stdlib.h>

// 추가 함수 선언
void list_to_set(arrlist_t *listp,
                 arrlist_t *setp);  // 리스트를 집합으로 변환 (중복 제거)
void show_status(arrlist_t *listp); // 좌표 범위 및 개수 출력
void show_board(arrlist_t *listp);  // 10x10 보드에 좌표 표시

int main() {
  arrlist_t mylist[3], myset[3];

  // 1. 데이터 입력 및 집합 생성부
  for (int i = 0; i < 3; i++) {
    printf("\n[리스트 %d] 요소 5개 입력 (번호 행 열 순서):\n", i + 1);
    init_list(&mylist[i], 5);
    input_list(&mylist[i]); // 내부적으로 elemcoord.c의 get_next() 호출

    init_list(&myset[i], 0);
    list_to_set(&mylist[i], &myset[i]); // 중복 좌표 제거

    printf("리스트 %d: ", i + 1);
    print_list(&mylist[i]);
    printf("집합 %d:   ", i + 1);
    print_list(&myset[i]);
  }

  // 2. 결과 선택 출력부
  int choice;
  printf("\n--- 보드 확인 서비스 ---\n");
  while (1) { 
    printf("확인할 집합 번호 입력 (1~3, 종료는 0): ");
    if (scanf("%d", &choice) != 1 || choice == 0)
      break;

    int idx = choice - 1;
    if (idx >= 0 && idx < 3) {
      printf("\n[선택한 집합 %d 정보]\n", choice);
      print_list(&myset[idx]);
      show_status(&myset[idx]); // 현재 집합의 r, c 최소/최대값 및 개수
      show_board(&myset[idx]);  // 10x10 화면에 표시
    } else {
      printf("잘못된 번호입니다.\n");
    }
  }

  // 3. 동적 할당 메모리 해제
  for (int i = 0; i < 3; i++) {
    free_list(&mylist[i]); // 리스트 내의 각 좌표 객체(coord) free
  }
  printf("프로그램을 종료합니다.\n");
  return 0;
}

/**
 * 리스트의 요소를 하나씩 확인하며 집합(중복 없는 리스트)에 추가
 * elemcoord.c에 정의된 compare()를 통해 두 좌표가 같은 위치인지 판별함
 */
void list_to_set(arrlist_t *listp, arrlist_t *setp) {
  for (int i = 0; i < len(listp); i++) {
    elem_t e = get_at(listp, i);
    if (find(setp, e) == -1) {
      add_list(setp, e);
    }
  }
}

/**
 * 현재 리스트(집합) 내 좌표들의 행/열 최소값과 최대값, 그리고 개수를 출력
 */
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

/**
 * 10x10 크기의 콘솔 화면에 좌표들의 위치를 시각화
 * 좌표가 있는 곳은 해당 번호의 일의 자리 숫자로, 없는 곳은 마침표('.')로 표시
 */
void show_board(arrlist_t *listp) {
  char board[10][10];

  // 보드 초기화
  for (int i = 0; i < 10; i++)
    for (int j = 0; j < 10; j++)
      board[i][j] = '.';

  // 좌표 표시
  for (int i = 0; i < len(listp); i++) {
    elem_t e = get_at(listp, i);
    if (e->r >= 0 && e->r < 10 && e->c >= 0 && e->c < 10) {
      board[e->r][e->c] = (e->n % 10) + '0';
      //행,열
    }
  }

  // 화면 출력
  printf("  0 1 2 3 4 5 6 7 8 9\n");
  for (int i = 0; i < 10; i++) {
    printf("%d ", i);
    for (int j = 0; j < 10; j++)
      printf("%c ", board[i][j]);
    printf("\n");
  }
}

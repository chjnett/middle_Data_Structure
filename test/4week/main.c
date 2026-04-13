/*
좌표리스트를 이용한 집합 변환
구조체 포인터를 요소로 사용해 데이터 추상화 구현*/
#define _CRT_SECURE_NO_WARNINGS
#include "arrlist.h"
#include <stdio.h>
#include <stdlib.h>

//추가 함수 선언
void list_to_set(arrlist_t*listp,arrlist_t* setp); //리스트를 집합으로 변환 (중복 제거)
void show_status(arrlist_t* listp); //좌표 범위 및 개수 출력
void show_board(arrlist_t* listp); //10x10 보드에 좌표

int main(){
  arrlist_t mylist[3],myset[3];
  //데이터 입력 및 집합 생성부

  for(int i=0;i<3;i++){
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
  //결과 선택 출력부
  int choice;
  printf("보드 확인 서비스");
  while(1){
    printf("확인할 집합 번호 입력 ");
    if (scanf("%d", &choice) != 1 || choice == 0)
      break;
    //인덱스는 0부터 시작하므로 입력값에서 1을 빼서 사용
    int idx=choice-1;
    if(idx>=0&&idx<3){
      printf("\n[선택한 집합 %d 정보\n]",choice);
      print_list(&myset[idx]);
      show_status(&myset[idx]); // 현재 집합의 r, c 최소/최대값 및 개수
      show_board(&myset[idx]);  // 10x10 화면에 표시
    }else{
      printf("잘못된 번호입니다\n");

    }
  }
  for(int i=0;i<3;i++){
    free_list(&mylist[i]);

  }
  printf("프로그램을 종료합니다");
  return 0;

}

/*
릿트의 요소*/




/**
 * [3주차] 배열 리스트를 활용한 집합(Set) 연산 구현
 */
#include "arrlist.h"
#include <stdio.h>
#include <stdlib.h>

// 리스트를 집합으로 변환: 중복된 요소를 제거하여 새로운 리스트 생성
void list_to_set(arrlist_t *listp, arrlist_t *setp) {
  init_list(setp, 0); // 빈 집합으로 초기화
  for (int i = 0; i < len(listp); i++) {
    int val = get_at(listp, i);
    //get_at:배열의 i번째 원소를 반환>>val에 저장
    // 결과 집합(setp)에 이미 해당 값이 없는 경우에만 추가 (중복 방지 핵심)
    //find:배열에 val이 있으면 그 위치를 반환, 없으면 -1을 반환
    if (find(setp, val) == -1) {
      //add_list:배열의 끝에 val을 추가
      add_list(setp, val);
    }
  }
}

// 합집합 (Union): 두 집합의 모든 원소를 하나로 합침 (중복 제외)
void hap(arrlist_t *set1, arrlist_t *set2, arrlist_t *result) {
  init_list(result, 0);
  // 1. 첫 번째 집합의 원소를 모두 넣음
  for (int i = 0; i < len(set1); i++)
    add_list(result, get_at(set1, i));
  // 2. 두 번째 집합의 원소 중 결과 집합에 없는 것만 골라 넣음
  for (int i = 0; i < len(set2); i++) {
    int val = get_at(set2, i);
    //find를 통해서 찾은 후 없으면 추가
    if (find(result, val) == -1)
      add_list(result, val);
  }
}

// 교집합 (Intersection): 두 집합에 공통으로 존재하는 원소만 추출
void gyo(arrlist_t *set1, arrlist_t *set2, arrlist_t *result) {
  init_list(result, 0);
  for (int i = 0; i < len(set1); i++) {
    int val = get_at(set1, i);
    // 두 번째 집합에도 그 원소가 있다면 공통 원소임
    if (find(set2, val) != -1) {
      add_list(result, val);
    }
  }
}

// 차집합 (Difference): set1에만 있고 set2에는 없는 원소만 추출
void cha(arrlist_t *set1, arrlist_t *set2, arrlist_t *result) {
  init_list(result, 0);
  for (int i = 0; i < len(set1); i++) {
    int val = get_at(set1, i);
    // 두 번째 집합에 해당 원소가 없을 때만 합격
    if (find(set2, val) == -1) {
      add_list(result, val);
    }
  }
}

int main() {
  arrlist_t list1, list2, list3;
  arrlist_t set1, set2, set3;
  arrlist_t res; // 연산 결과를 담을 리스트

  // 리스트와 집합을 관리하기 쉽게 포인터 배열로 구성
  arrlist_t *arr_listp[3] = {&list1, &list2, &list3};
  arrlist_t *arr_setp[3] = {&set1, &set2, &set3};

  // 1. 초기 데이터 생성 및 화면 출력
  for (int i = 0; i < 3; i++) {
    init_list(arr_listp[i], 10);            // 10개짜리 리스트 초기화
    input_list(arr_listp[i]);               // 랜덤 데이터 채움
    list_to_set(arr_listp[i], arr_setp[i]); // 중복 제거하여 집합으로 변환

    printf("리스트%d: ", i + 1);
    print_list(arr_listp[i]);
    printf("집합 %d: ", i + 1);
    print_list(arr_setp[i]);
  }

  int idx1, idx2;
  printf("\n연산할 집합 번호 2개 입력 (예: 1 2, 종료는 문자 입력):\n");
  while (1) {
    printf(">> ");
    if (scanf("%d %d", &idx1, &idx2) != 2)
      break; // 정수 두 개가 아니면 종료

    // 사용자가 입력한 번호(1~3)를 인덱스(0~2)로 변환
    arrlist_t *s1 = arr_setp[idx1 - 1];
    arrlist_t *s2 = arr_setp[idx2 - 1];

    // 연산 결과 출력
    printf("합: ");
    hap(s1, s2, &res);
    print_list(&res);
    printf("교: ");
    gyo(s1, s2, &res);
    print_list(&res);
    printf("차: ");
    cha(s1, s2, &res);
    print_list(&res);
  }

  printf("프로그램을 종료합니다.\n");
  return 0;
}
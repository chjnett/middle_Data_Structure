#include "arrlist.h"
#include <stdio.h>

// 리스트를 집합으로 바꾸는 함수 (중복 제거)
void list_to_set(arrlist_t *listp, arrlist_t *setp) {
  init_list(setp, 0);
  for (int i = 0; i < len(listp); i++) {
    int val = get_at(listp, i);
    // TODO: (1) setp 집합 내에 현재 val이 이미 있는지 find()로 검사하세요.
    // 그리고 없다면(-1을 리턴받았다면) add_list()로 집어넣으세요.
  }
}

// 합집합
void hap(arrlist_t *set1, arrlist_t *set2, arrlist_t *result) {
  init_list(result, 0);
  // 첫 번째 집합은 무조건 다 넣기
  for (int i = 0; i < len(set1); i++)
    add_list(result, get_at(set1, i));

  // TODO: (2) 두 번째 집합의 원소를 result에 없는 것만 골라 넣으세요.
}

// 교집합
void gyo(arrlist_t *set1, arrlist_t *set2, arrlist_t *result) {
  init_list(result, 0);
  for (int i = 0; i < len(set1); i++) {
    // TODO: (3) set1의 원소 중 set2에도 속한 원소만 result에 넣으세요.
    int val = get_at(set1, i);
  }
}

// 차집합
void cha(arrlist_t *set1, arrlist_t *set2, arrlist_t *result) {
  init_list(result, 0);
  for (int i = 0; i < len(set1); i++) {
    // TODO: (4) set1의 원소 중 set2에 속하지 않는 원소만 result에 넣으세요.
    int val = get_at(set1, i);
  }
}

int main() {
  arrlist_t list1, list2, list3;
  arrlist_t set1, set2, set3;
  arrlist_t res;

  arrlist_t *arr_listp[3] = {&list1, &list2, &list3};
  arrlist_t *arr_setp[3] = {&set1, &set2, &set3};

  for (int i = 0; i < 3; i++) {
    init_list(arr_listp[i], 10);
    input_list(arr_listp[i]);
    list_to_set(arr_listp[i], arr_setp[i]);

    printf("리스트%d: ", i + 1);
    print_list(arr_listp[i]);
    printf("집합 %d:  ", i + 1);
    print_list(arr_setp[i]);
  }

  int idx1, idx2;
  printf("\n연산할 집합 번호 2개 입력 (예: 1 2, 종료는 문자 입력):\n");
  while (1) {
    printf(">> ");
    if (scanf("%d %d", &idx1, &idx2) != 2)
      break;

    arrlist_t *s1 = arr_setp[idx1 - 1];
    arrlist_t *s2 = arr_setp[idx2 - 1];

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

  return 0;
}

/*
arrlist.c
독립적인 공통 배열 리스트 연산 구현
*/
#include <stdio.h>
#include <stdlib.h>
#include "arrlist.h"
//리스트의 초기 크기 결정
void init_list(arrlist_t*listp,int sz){
  listp->size=sz;
}
// 설정된 크기만큼 get_next()를 호출하여 요소를 채움
void input_list(arrlist_t* listp){
  for(int i=0;i<listp->size;++i){
    listp->array[i]=get_next();
  }
}
//리스트 내의 모든 요소를 str() 함수를 이용해 출력
void print_list(arrlist_t* listp){
  for(int i=0;i<listp->size;++i){
    printf("%s",str(listp->array[i]));
}
  printf("\n");
}
//리스트의 맨 끝에 추가를 해주고 size증가
void add_list(arrlist_t* listp,elem_t e){
  listp->array[listp->size++]=e;
}
//compare()함수를 사용해 리스트 내에 동일한 요소가 있는지 확인
/*
compare함수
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

//모든 위치 정보가 일치하면 0을 반환
*/
int find(arrlist_t* listp,elem_t e){
  for(int i=0;i<listp->size;i++){
    if(compare(listp->array[i],e)==0){
      //compare함수는 모든 행,열이 같은 경우에만 0을 반환>>index i반환
      return i; //찾은 경우 인덱스 반환
    }

  }
  return -1; //찾지 못한 경우

}
//지정된 인덱스의 요소를 반환
elem_t get_at(arrlist_t* listp,int index){
  return listp->array[index];

}
//리스트의 현재 크기를 반환
int len(arrlist_t*listp){
  return listp->size;

}
//리스트 내부의 각 요소가 가진 동적 메모리를 해제
void free_list(arrlist_t* listp){
  for(int i=0;i<listp->size;i++){
    free_elem(listp->array[i]);
  }
  listp->size=0;
}

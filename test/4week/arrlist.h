/*
배열 리스트 adt의 구조 및 연산 선언
*/
#ifndef _ARRLIST_H_
#define _ARRLIST_H_


#include "elem.h"

//배열 리스트 구조체 정의
typedef struct {
  elem_t array[100];  //요소를 저장할 고정 크기 배열
  int size;            //현재 리스트에 저장된 항목의 개수
} arrlist_t;

//리스트 adt 기본 연산 함수들
void init_list(arrlist_t *listp, int sz);
void input_list(arrlist_t *listp);
void print_list(arrlist_t *listp);
void add_list(arrlist_t *listp, elem_t e);
int find(arrlist_t *listp, elem_t e);
elem_t get_at(arrlist_t *listp, int index);
int len(arrlist_t *listp);
void free_list(arrlist_t *listp);

#endif

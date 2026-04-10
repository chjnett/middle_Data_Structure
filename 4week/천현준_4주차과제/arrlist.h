/**
 * 파일명: arrlist.h
 * 용도: 배열 리스트(Array List) ADT의 구조 및 연산 선언
 */
#ifndef _ARRLIST_H_
#define _ARRLIST_H_

#include "elem.h"

// 배열 리스트 구조체 정의
typedef struct {
    elem_t array[100]; // 요소를 저장할 고정 크기 배열
    int size;          // 현재 리스트에 저장된 항목의 개수
} arrlist_t;

// 리스트 ADT 기본 연산 함수들
void init_list(arrlist_t* listp, int sz);             // 리스트 초기화
void input_list(arrlist_t* listp);                    // 리스트 요소 일괄 입력
void print_list(arrlist_t* listp);                    // 리스트 전체 요소 출력
void add_list(arrlist_t* listp, elem_t e);            // 리스트 끝에 요소 추가
int find(arrlist_t* listp, elem_t e);                 // 특정 요소의 위치 탐색
elem_t get_at(arrlist_t* listp, int index);           // 특정 인덱스의 요소 반환
int len(arrlist_t* listp);                            // 리스트의 길이 반환
void free_list(arrlist_t* listp);                     // 리스트 내 모든 요소 메모리 해제

#endif

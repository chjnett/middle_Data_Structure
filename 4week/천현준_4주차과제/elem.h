/**
 * 파일명: elem.h
 * 용도: 요소 타입(좌표 구조체) 정의 및 처리 함수 선언
 */
#ifndef _ELEM_H_
#define _ELEM_H_

// 좌표 정보를 저장하는 구조체
typedef struct xy {
    int n; // 좌표 번호
    int r; // 행 (Row)
    int c; // 열 (Column)
} coord;

// 자료구조에서 범용적으로 사용할 요소 타입을 coord 포인터로 정의
typedef coord* elem_t;

// 요소 타입에 종속적인 함수 전방 선언
char* str(elem_t e);                     // 요소를 문자열로 변환 (출력용)
elem_t get_next();                       // 다음 요소 정보를 입력받아 생성
void free_elem(elem_t e);                // 요소에 할당된 메모리 해제
int compare(elem_t lhs, elem_t rhs);     // 두 요소의 크기 비교 (집합 연산용)

#endif


//n>>좌표 번호,r>>행,c>>열


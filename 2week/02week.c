// [2주차] 문자열 동적 할당 및 배열 리스트 기본 CRUD 구현
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>  // malloc, free 사용을 위해 필요
#include <string.h>  // strlen, strncpy 사용을 위해 필요

int size;           // 리스트에 저장된 현재 데이터 개수 (전역변수로 0 자동 초기화)
char* numbers[100]; // 문자열의 주소를 저장할 포인터 배열 (최대 100개)

/**
 * 사용자로부터 단어 하나를 입력받아 그 길이에 딱 맞는 메모리 공간을 
 * 힙(Heap) 영역에 할당하고 주소를 반환하는 함수
 */
char* get_next() {
    char buf[20]; // 입력을 잠시 담아둘 임시 버퍼
    
    // scanf가 값을 정상적으로 입력받으면 1을 반환함
    if (scanf("%19s", buf) != 1) return NULL;

    // (실제 글자수 + 1)만큼 메모리 할당: '+1'은 문자열 끝의 널 문자(\0) 공간
    char* chptr = (char*)malloc((strlen(buf) + 1) * sizeof(char));
    if (chptr == NULL) return NULL; // 메모리 할당 실패 시 방어 코드

    // 버퍼(buf)의 내용을 새로 만든 힙 공간(chptr)으로 복사
    strncpy(chptr, buf, strlen(buf) + 1);
    
    return chptr; // 새로 할당된 메모리의 시작 주소 반환
}

/**
 * 프로그램 종료 전, 동적 할당된 모든 메모리를 해제하여 메모리 누수를 방지함
 */
void free_list() {
    for (int i = 0; i < size; i++)
        free(numbers[i]); // 배열의 각 칸이 가리키는 힙 메모리 해제
}

/**
 * 리스트 초기 데이터를 입력받는 함수
 */
void input_list(int count) {
    for (int i = 0; i < count; i++) {
        // get_next()가 반환한 주소를 배열에 순차적으로 저장
        numbers[size++] = get_next();
    }
}

/**
 * 리스트의 모든 문자열을 한 줄로 출력
 */
void print_list() {
    for (int i = 0; i < size; i++) {
        printf("%s ", numbers[i]);
    }
    printf("\n");
}

/**
 * 리스트 맨 끝에 새로운 문자열 추가
 */
void add_list(char* val) {
    printf("값 %s를 리스트 맨 끝에 추가합니다.\n", val);
    numbers[size++] = val;
}

/**
 * 특정 위치(pos)에 문자열 삽입
 * pos부터 끝까지의 데이터들을 한 칸씩 뒤로 밀어 공간 확보
 */
void insert_list(int pos, char* val) {
    printf("값 %s를 리스트 %d번째에 삽입합니다.\n", val, pos);
    for (int k = size - 1; k >= pos; k--) {
        numbers[k + 1] = numbers[k]; // 한 칸씩 뒤로 이동
    }
    numbers[pos] = val; // 빈 자리에 새 값 저장
    size++; // 전체 개수 증가
}

/**
 * 특정 위치(pos)의 데이터 삭제
 * 삭제된 주소를 반환하여 호출 측에서 free()할 수 있게 함
 */
char* delete_list(int pos) {
    char* saved = numbers[pos]; // 삭제할 주소 미리 보관

    for (int k = pos; k < size - 1; k++) {
        numbers[k] = numbers[k + 1]; // 뒤에 있는 것들을 한 칸씩 앞으로 당김
    }
    printf("%d번째 값을 삭제합니다. 값=%s\n", pos, saved);
    size--; // 전체 개수 감소
    return saved; // 삭제된 메모리의 주소 반환
}

/**
 * 특정 위치(pos)의 데이터를 새 값(val)으로 변경
 * 이전 주소를 반환하여 메모리 해제 기회를 제공함
 */
char* update_list(int pos, char* val) {
    char* result = numbers[pos]; // 기존에 있던 주소 보관
    numbers[pos] = val;         // 새로운 주소로 교체

    printf("%d번째 값을 %s로 변경합니다. 이전값=%s\n", pos, val, result);
    return result; // 이전 주소 반환
}

/**
 * 메뉴를 통해 리스트 연산을 골라 실행하는 루프
 */
void run_menu() {
    int pos = -1;
    char* val_ptr = NULL;
    int menu = 0;
    while (1) {
        printf("\n(1) 끝에 추가 (2) 위치 삽입 (3) 삭제 (4) 수정 (5) 종료\n");
        printf(" 메뉴선택 => ");
        scanf("%d", &menu);
        if (menu >= 5) break;

        switch (menu) {
        case 1: 
            printf("추가할 값 입력: ");
            add_list(get_next());
            print_list();
            break;
        case 2:
            printf("위치와 값 입력: ");
            scanf("%d", &pos);
            insert_list(pos, get_next());
            print_list();
            break;
        case 3: 
            printf("삭제할 위치 입력: ");
            scanf("%d", &pos);
            val_ptr = delete_list(pos);
            if (val_ptr) free(val_ptr); // 힙 메모리 해제 필수!
            print_list();
            break;
        case 4:
            printf("수정할 위치와 새 값 입력: ");
            scanf("%d", &pos);
            val_ptr = update_list(pos, get_next());
            if (val_ptr) free(val_ptr); // 이전 힙 메모리 해제
            print_list();
            break;
        default: break;
        }
    }
}

int main() {
    int count;
    printf("초기 문자열 개수 입력: ");
    scanf("%d", &count);
    printf("%d개의 문자열을 입력하세요: ", count);

    input_list(count);
    print_list();

    run_menu();
    free_list(); // 할당된 모든 메모리 해제
    printf("\n프로그램을 종료합니다.\n");
    return 0;
}



/*
    strcpy(dest,src);
    dest>>복사한 데이터를 저장할 바구니:동적 할당된 포인터
    src>>복사할 원본 데이터:문자열의 끝에 있는 nul문자를 만날 때까지 읽아서 dest로 옮김
    

    strcnpy(dest,scr,n);
    dest>>복사될 목적지 주소
    src>>복사할 원본 주소 
    n>>몇 글자까지 복사할 지 결정

*/

// strncpy를 활용하는 코드
// char origin[]="ApplePie";
// char basket[5];

// strncpy(basket,origin,4);
//strncpy는 복사후 널 문자를 생략하므로 직접 추가
// basket[4]='\0';

// printf("%s",basket);  출력결과:Appl



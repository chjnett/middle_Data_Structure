//리스트의 실제 동작을 구현하는 파일 다른 프로젝트 재사용 가능
#include<stdio.h>
#include<stdlib.h>
#include "arrlist.h"

//초기화:쓰레기 값이 있는 size를 0또는 지정된 값으로 설정
void init_list(arrlist_t* listp,int sz){
    listp->size=sz;
}
void print_list(arrlist_t* listp) {
    for (int i = 0; i < listp->size; i++) {
        
        printf("%d, ", listp->array[i]);
    }
    printf("\n"); // 다 출력하고 줄바꿈
}
void input_list(arrlist_t* listp) {
    
    for (int i = 0; i < listp->size; i++) {
        listp->array[i] = rand() % 20; 
    }
}

//요소 추가:size 위치에 값을 넣고 size 1을 증가시킴
void add_list(arrlist_t* listp,int e){
    listp->array[listp->size++]=e;

}

//값 찾기:배열을 순회하면 일치하는 값이 있는지 검사
int find(arrlist_t* listp,int e){
    for(int i=0;i<listp->size;i++){
        if(listp->array[i]==e) return i;
    }
    return -1;
}
int get_at(arrlist_t* listp,int index){
    return listp->array[index];

}
int len(arrlist_t* listp){
    return listp->size;

}

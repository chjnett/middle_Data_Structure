#ifndef ARRLIST_H
#define ARRLIST_H

// 리스트 상태 저장을 위한 구조체
typedef struct {
  int size;
  int array[100];
} arrlist_t;

void init_list(arrlist_t *listp, int sz);
void input_list(arrlist_t *listp);
void print_list(arrlist_t *listp);
void add_list(arrlist_t *listp, int e);
int find(arrlist_t *listp, int e);
int get_at(arrlist_t *listp, int index);
int len(arrlist_t *listp);

#endif

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int size = 0;
char *numbers[100];

char *get_next() {
  char buf[20];
  if (scanf("%19s", buf) != 1)
    return NULL;

  // TODO: (1) buf의 (문자 길이 + 1)만큼 malloc을 이용해 힙 영역을 할당하세요.
  char *chptr = NULL; // 이 부분을 수정하세요

  if (chptr == NULL)
    return NULL;

  // TODO: (2) 할당받은 chptr 영역으로 buf 안의 문자열을 복제하세요. (strncpy
  // 사용)

  return chptr;
}

void print_list() {
  for (int i = 0; i < size; i++) {
    printf("%s ", numbers[i]);
  }
  printf("\n");
}

void input_list(int count) {
  for (int i = 0; i < count; i++)
    numbers[size++] = get_next();
}

void add_list(char *val) {
  if (size < 100)
    numbers[size++] = val;
}

void insert_list(int pos, char *val) {
  // TODO: (3) pos 위치부터 맨 끝 위치까지의 요소들을 한 칸씩 뒤로 미루세요.
  // 힌트: size - 1 부터 시작하여 pos 위치까지 역순으로 이동시켜야 덮어씌워지지
  // 않습니다.

  // 이동이 끝났다면 빈자리에 val 삽입
  numbers[pos] = val;
  size++;
}

char *delete_list(int pos) {
  char *saved = numbers[pos]; // 삭제될 주소 보관

  // TODO: (4) pos 다음 요소(pos + 1)부터 끝까지를 한 칸씩 앞으로 당기세요.
  // 힌트: 앞에서부터 값을 가져와 채워야 안전하게 덮어씌워집니다.

  size--;
  return saved; // 메인에서 free() 할 수 있도록 주소를 리턴
}

char *update_list(int pos, char *val) {
  char *result = numbers[pos];
  numbers[pos] = val;
  return result;
}

void free_list() {
  for (int i = 0; i < size; i++)
    free(numbers[i]);
}

int main() {
  int count;
  printf("초기 문자열 개수 입력: ");
  scanf("%d", &count);

  input_list(count);
  print_list();

  int pos, menu;
  char *val_ptr = NULL;

  while (1) {
    printf("\n(1)끝 추가 (2)중간 삽입 (3)삭제 (4)수정 (5)종료\n메뉴 선택: ");
    scanf("%d", &menu);
    if (menu >= 5)
      break;

    switch (menu) {
    case 1:
      add_list(get_next());
      print_list();
      break;
    case 2:
      scanf("%d", &pos);
      insert_list(pos, get_next());
      print_list();
      break;
    case 3:
      scanf("%d", &pos);
      val_ptr = delete_list(pos);
      if (val_ptr)
        free(val_ptr);
      print_list();
      break;
    case 4:
      scanf("%d", &pos);
      val_ptr = update_list(pos, get_next());
      if (val_ptr)
        free(val_ptr);
      print_list();
      break;
    }
  }
  free_list();
  return 0;
}

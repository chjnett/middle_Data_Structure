#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_SIZE 100
#define WALL '#'
#define ROAD '.'
#define GOAL 'G'
#define VISIT '0'
#define PATH '+'

int input_maze(char (*maze)[MAZE_SIZE]);
void print_maze(char (*maze)[MAZE_SIZE], int sz);
int find_miro(char (*maze)[MAZE_SIZE], int maze_size);
void push_next(Stack *sp, elem_t here, char (*maze)[MAZE_SIZE], int sz);
int is_neighbor(elem_t p1, elem_t p2);

elem_t entry = {0, 0};
char maze[MAZE_SIZE][MAZE_SIZE];
int maze_size;

int main(void) {
  maze_size = input_maze(maze);
  find_miro(maze, maze_size);
  return 0;
}

int is_neighbor(elem_t p1, elem_t p2) {
  return (abs(p1.r - p2.r) + abs(p1.c - p2.c) < 2);
}

int find_miro(char (*maze)[MAZE_SIZE], int sz) {
  Stack s, path;
  init_stack(&s);
  init_stack(&path);

  elem_t here = entry;
  push(&s, here);

  printf("시작하려면 엔터\n");
  getchar();

  while (!is_empty(&s)) {
    here = pop(&s);

    if (!is_empty(&path)) {
      elem_t prev = peek(&path);
      if (!is_neighbor(prev, here)) {
        while (!is_empty(&path) && !is_neighbor(peek(&path), here)) {
          elem_t back = pop(&path);
          maze[back.r][back.c] = VISIT;
        }
        printf("갈림길로 되돌아감. 현재 위치 %s\n", str(here));
        printf("현재 스택: ");
        print_stack(&s);
        print_maze(maze, sz);
      }
    }

    if (maze[here.r][here.c] == GOAL) {
      printf("성공\n");
      print_maze(maze, sz);
      return 1;
    }

    maze[here.r][here.c] = PATH;
    push(&path, here);
    push_next(&s, here, maze, sz);
  }

  printf("실패\n");
  return 0;
}

void push_next(Stack *sp, elem_t here, char (*maze)[MAZE_SIZE], int sz) {
  int r = here.r;
  int c = here.c;
  int dr[] = {-1, 0, 1, 0};
  int dc[] = {0, -1, 0, 1};

  for (int i = 0; i < 4; i++) {
    int nr = r + dr[i];
    int nc = c + dc[i];
    if (nr >= 0 && nr < sz && nc >= 0 && nc < sz) {
      if (maze[nr][nc] == ROAD || maze[nr][nc] == GOAL) {
        elem_t next = {nr, nc};
        push(sp, next);
      }
    }
  }
}

int input_maze(char (*maze)[MAZE_SIZE]) {
  int sz;
  printf("미로 크기: ");
  if (scanf("%d", &sz) != 1)
    return 0;
  while (getchar() != '\n')
    ;
  for (int i = 0; i < sz; i++) {
    scanf("%s", maze[i]);
  }
  return sz;
}

void print_maze(char (*maze)[MAZE_SIZE], int sz) {
  for (int i = 0; i < sz; i++) {
    printf("%s\n", maze[i]);
  }
  printf("\n");
}

// gcc -o miro_app miro.c stack.c elemchar.c
// ./miro_app < input.txt
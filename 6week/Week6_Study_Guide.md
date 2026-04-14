# 6주차: 스택(Stack)을 이용한 미로 탐색 튜토리얼 🚀

이 문서는 6주차 과제인 **"스택을 활용한 미로 탐색"** 프로그램의 구조를 체계적으로 파악하고 코드를 직접 따라 치며 학습할 수 있도록 만들어졌습니다.

---

## 🧠 전체적인 큰 틀 (Architecture)

우리는 미로(Maze) 속을 헤매면서 길을 찾으려고 합니다. 길을 잃거나 막다른 골목이 나오면 어떻게 해야 할까요? 바로 **"갈림길이 있던 이전의 위치로 돌아가서"** 다른 길을 선택해야 합니다. 이것이 이 문제의 핵심이자, **스택(Stack)** 자료구조를 사용하는 이유입니다.

### 📝 작동 원리 요약 (깊이 우선 탐색, DFS)
1. **갈 수 있는 길을 찾는다:** 현재 내 위치의 `상하좌우`를 살피고 갈 수 있는 길(Road)들을 스택 메모리(`s`)에 차곡차곡 넣어둡니다.
2. **이동한다:** 스택의 최상단 요소를 `Pop()`해서 나의 위치를 이동합니다. 그리고 내가 걸어온 길을 기록하는 또 다른 스택(`path`)에도 발자취를 남깁니다.
3. **막다른 골목인가?:** 만약 더 이상 갈 수 있는 길을 찾지 못했다면(혹은 방금 전 위치와 이어진 경로가 아니라면), 다른 남은 길을 찾기위해 스택에서 `Pop`을 하며 막다른 길을 다시 되돌아옵니다 (이 과정이 **백트래킹**).
4. **목표(Goal)인지 확인한다:** 도착점(`G`) 에 도달할 때 까지 반복합니다.

### 📂 파일 구조 및 분업
- **`elem.h` / `elemchar.c`**: 미로에서 나의 'x, y 좌표'를 구조체 하나로 다루기 위한 보조 파일입니다. (좌표 모델).
- **`stack.h` / `stack.c`**: 다음 갈 길을 킵해두고 되돌아나오게 도와줄 본격적인 **스택(Stack)** 기능을 구현한 파일입니다. 
- **`miro.c`**: `main()` 함수가 존재하며, 위에 구현된 `stack.c`와 `elemchar.c`를 종합하여 퍼즐 풀 듯 미로를 푸는 핵심 로직 파일입니다.
- **`input.txt`**: 테스트할 미로 지도 내용 (크기, 벽, 길, 도달 위치)가 적인 파일.

---

## 💻 코드 따라치기 가이드

수업 내용을 기반으로 한줄씩 세세한 주석을 달아두었습니다. 아래 코드를 하나씩 복사/붙여넣기 하기보단 주석을 음미하며 그대로 따라 타이핑 해보는 것을 강력히 추천합니다!

### 1단계: 미로 위치 정보 정의 (`elem.h` & `elemchar.c`)

좌표를 나타내는 `elem.h`를 만듭니다. 우리는 `[행, 열]` 값이 한몸처럼 묶여다녀야 하므로 구조체로 묶습니다.

**[파일 만들기 1: `elem.h`]**
```c
#ifndef ELEM_H
#define ELEM_H

// 미로에서의 좌표(행, 열)를 표현하기 위한 구조체
typedef struct point {
    int r; // 가로(행, row)
    int c; // 세로(열, column)
} elem_t;

// 좌표를 눈으로 보기 쉬운 문자열 형태로 변환해주는 함수의 선언입니다.
char* str(elem_t e);

#endif
```

**[파일 만들기 2: `elemchar.c`]**
```c
#include "elem.h"
#include <stdio.h>

char outbuf[20]; // 변환된 문자열 결과를 임시 보관할 버퍼

// elem_t 구조체에 있는 r, c 값을 읽어 수학 좌표축 "(r, c)"같은 형태로 변환해서 문자열로 넘겨줍니다. 
// 그냥 디버깅(출력)할때 보기 좋으라고 만든 유틸 함수입니다.
char *str(elem_t e) {
  sprintf(outbuf, "(%d, %d)", e.r, e.c); 
  return outbuf;
}
```

---

### 2단계: 핵심 자료구조 스택 만들기 (`stack.h` & `stack.c`)

우리는 미로 탐색을 하다 돌아오기 위해 기억력 저장소인 `Stack(스택)`을 만들어야 합니다 (LIFO, 후입선출).

**[파일 만들기 3: `stack.h`]**
```c
#ifndef STACK_H
#define STACK_H

#include "elem.h"
#define MAX_STACK_SIZE 100 // 저장할수 있는 갯수 최대 100개로 지정 

// 스택의 구조: 배열과 top 커서
typedef struct {
  elem_t data[MAX_STACK_SIZE]; // 좌표값 하나하나를 기록할 거대한 배열 변수
  int top;                     // 다음 데이터를 담을 배열의 인덱스를 가리킵니다. 즉 데이터가 몇개 들었나 개수이기도 함.
} Stack;

// 스택을 사용하기 위한 필수 동작 선언들
void init_stack(Stack *s);       // 스택 초기화
int is_empty(Stack *s);          // 스택이 비어있는지 확인
int is_full(Stack *s);           // 스택이 꽉 찼는지 확인
void push(Stack *s, elem_t e);   // 스택 최상단에 데이터 넣기
elem_t pop(Stack *s);            // 스택 최상단 데이터 뽑아서 가져오기
elem_t peek(Stack *s);           // 맨 위 데이터 '엿보기' (뽑지 않고 뭐있는지만 확인)
void print_stack(Stack *s);      // 그냥 화면에 다 찍어주는 용도

#endif
```

**[파일 만들기 4: `stack.c`]**
```c
#include "stack.h"
#include <stdio.h>

// 스택 초기화: 초기 top 위치는 0에서 시작!!
void init_stack(Stack *s) { 
    s->top = 0; 
}

// 스택이 비었다는 것은 top이 바닥인 0을 가리킨 다는 의미!
int is_empty(Stack *s) { 
    return (s->top == 0); 
}

// 배열크기(MAX 100)와 똑같으면 가득 찼다는 뜻.
int is_full(Stack *s) { 
    return (s->top == MAX_STACK_SIZE); 
}

// 푸시 연산 (값을 넣을때)
void push(Stack *s, elem_t e) {
  if (is_full(s)) // 꽉 찼는지 먼저 확인해서 에러 예방
    return;
    
  // s->top이 가리키는 현재 자리에 e를 넣고, top의 값을 ++로 한 칸 다음올 이동 시킵니다.
  s->data[(s->top)++] = e; 
}

// 팝 연산 (값을 버리며 넘겨받을 때)
elem_t pop(Stack *s) {
  if (is_empty(s)) { 
    // 비어있는데 달라고 떼쓰면 에러코드 대용으로 -1, -1을 돌려줌
    elem_t err = {-1, -1};
    return err;
  }
  
  // top을 --해서 한칸 내려 현재 가장 위의 있는 값이 되게 하고, 그 안의 값을 돌려줌.
  return s->data[--(s->top)];
}

// 엿보기 연산
elem_t peek(Stack *s) {
  if (is_empty(s)) {
    elem_t err = {-1, -1};
    return err;
  }
  
  // top이 다음 빈공간을 가리키기 때문에 -1번째를 줘야 가장 최상단 데이터라는점 주의!!
  return s->data[s->top - 1]; 
}

// 스택 안의 정보 쭉 출력 (디버깅용)
void print_stack(Stack *s) {
  for (int i = 0; i < s->top; i++)
    printf("%s ", str(s->data[i])); 
  printf("\n");
}
```

---

### 3단계: 미로 문제 해결 시작! (`miro.c`)

모든 준비물이 완성되었습니다. 이제 깊이우선탐색(DFS) 알고리즘을 사용한 로직을 구현합니다.

**[파일 만들기 5: `miro.c`]**
```c
#include "stack.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_SIZE 100 // 맵 사이즈 제한

// 코드 안에서 사용할 기호(맵 상태표시) 정의
#define WALL '#'   // 여긴 못가 (벽)
#define ROAD '.'   // 어 길이다! (빈공간)
#define GOAL 'G'   // 최종 도착 목적지
#define VISIT '0'  // 아까 와봤는데 막다른 길이었음 (방문 흔적 기록) -> 중요! 무한 반복 이동 방지
#define PATH '+'   // 지금 내가 가고있는 올바른 메인 경로

// 파일 가장 밑에서 구현할 함수들. 이름만 먼저 올려둡니다. (컴파일러에게 선언)
int input_maze(char (*maze)[MAZE_SIZE]);
void print_maze(char (*maze)[MAZE_SIZE], int sz);
int find_miro(char (*maze)[MAZE_SIZE], int maze_size);
void push_next(Stack *sp, elem_t here, char (*maze)[MAZE_SIZE], int sz);
int is_neighbor(elem_t p1, elem_t p2);

elem_t entry = {0, 0}; // 시작점 (0,0) (전역 변수 설정)
char maze[MAZE_SIZE][MAZE_SIZE]; // 100x100 크기의 미로 공간 메모리 설정 완료
int maze_size; 

int main(void) {
  maze_size = input_maze(maze); // 키보드(또는 파일)로부터 미로 그림을 입력 받습니다.
  find_miro(maze, maze_size);   // 탐색 알고리즘 시작!
  return 0;
}

// 두 좌표가 상하좌우로 붙어있는가 판별 --------------------------- 
// | 가로 차이 | + | 세로 차이 | 를 구해서 거리가 1이어야만 인접한 이웃 타일입니다. 대각선은 2이므로 배제됨
int is_neighbor(elem_t p1, elem_t p2) {
  return (abs(p1.r - p2.r) + abs(p1.c - p2.c) < 2);
}


// 이 코드의 꽃이자 핵심 엔진 (미로 탐색 알고리즘 부분) -----------------
int find_miro(char (*maze)[MAZE_SIZE], int sz) {
  Stack s; // '내가 나중에 가볼 후보 지역' 들을 저장할 스택
  Stack path; // '내가 현재 차곡차곡 밟고 가고 있는 길' 목록을 저장할 스택
  
  init_stack(&s);
  init_stack(&path);

  elem_t here = entry; // 현재 나의 위치 (0,0) 지정
  push(&s, here);      // 스택 s 안에 나의 첫 위치를 담아두고 여행 탐색 시작!

  printf("시작하려면 엔터\n");
  getchar(); // 키보드 엔터를 기다리는 효과

  // 이 While 루프가 제일 중요! 계속 스택을 비우면서 움직인다. (s안에 검사해볼 길이 하나라도 있다면)
  while (!is_empty(&s)) {
    // 1. 길을 하나 꺼낸다.
    here = pop(&s);  

    // 2. 여기가 막다른 골목이라 뒤로 빽(Back) 해야 하는가? (백트래킹)
    // - 만약 걸어온 경로가(path) 비지 않았고, 지금 가려는 곳(here) 이 내 바로 직전 위치(방금 지난곳) 근처가 아니라면? 
    // -> 이건 길이 끊어져서 스택 아래 깔려있던 예전 갈림길로 워프 하는 중이라는 증거입니다.
    if (!is_empty(&path)) {
      elem_t prev = peek(&path); 
      if (!is_neighbor(prev, here)) {
        // 그러면 path 스택을 털어내면서 온길을 다시 되짚어 뒤로 걸어 나옵니다. 잘못된 길이므로 '0(VISIT)'을 찍어 놓습니다.
        while (!is_empty(&path) && !is_neighbor(peek(&path), here)) {
          elem_t back = pop(&path);
          maze[back.r][back.c] = VISIT; // 왔던 길은 실패한 방문(0) 기록 처리
        }
        
        printf("갈림길로 되돌아감. 현재 위치 %s\n", str(here));
        printf("현재 스택: ");
        print_stack(&s);
        print_maze(maze, sz);
      }
    }

    // 3. 목적지(G) 도착 확인!
    if (maze[here.r][here.c] == GOAL) {
      printf("성공\n");
      print_maze(maze, sz); // 최종 지도 그려줌
      return 1;
    }

    // 4. 도착 지점이 아니라면
    maze[here.r][here.c] = PATH; // 내가 서있는 이 자리는 성공으로 가고있는 길(+) 이라고 칠함.
    push(&path, here);           // 지나간 길 스택에 쌓기
    push_next(&s, here, maze, sz); // <<-- 내주변 상, 하, 좌, 우 탐색해서 갈만한 도로를 s배열에 푸시함! (밑에 함수 구현)
  }

  // 스택이 바닥났는데 여태 return 1 못했다면 미로가 아예 막혔다는 뜻! 탈출 실패.
  printf("실패\n");
  return 0; 
}


// 다음으로 갈수 있는 갈림길 모두 스택(s)에 킵해두기 ------------------
void push_next(Stack *sp, elem_t here, char (*maze)[MAZE_SIZE], int sz) {
  int r = here.r;
  int c = here.c;
  
  // dr, dc 기법: (위, 오른쪽, 아래, 왼쪽) 순서대로 4방위를 간편히 순회하기 위한 패턴
  int dr[] = {-1, 0, 1, 0}; 
  int dc[] = {0, -1, 0, 1}; 

  for (int i = 0; i < 4; i++) {
    int nr = r + dr[i]; // nr(New Row)
    int nc = c + dc[i]; // nc(New Col)
    
    // 배열 경계를 넘지 않는 안전한 장소인지 1차 필터링
    if (nr >= 0 && nr < sz && nc >= 0 && nc < sz) {
      // 2차 필터링: 도로(.)거나 목적지(G) 이면! 방문했던 길(0) 이나 벽(#) 이라면 걸러짐.
      if (maze[nr][nc] == ROAD || maze[nr][nc] == GOAL) {
        elem_t next = {nr, nc};
        push(sp, next); // 여길 후보지에 추가함
      }
    }
  }
}

// -------------------------------------------------------------
// 이하 입력 & 출력 유틸리티 함수들

// 시작할 때 미로 크기 및 지도 값 받기 (input.txt의 내용)
int input_maze(char (*maze)[MAZE_SIZE]) {
  int sz;
  printf("미로 크기: ");
  if (scanf("%d", &sz) != 1) return 0;
  while (getchar() != '\n'); 
  for (int i = 0; i < sz; i++) {
    scanf("%s", maze[i]);
  }
  return sz;
}

// 현재 맵(maze) 배열 예쁘게 그리기
void print_maze(char (*maze)[MAZE_SIZE], int sz) {
  for (int i = 0; i < sz; i++) {
    printf("%s\n", maze[i]);
  }
  printf("\n");
}
```

---

### 4단계: 테스트 (컴파일 및 실행)

`input.txt` 파일을 만듭니다.

**[파일 만들기 6: `input.txt`]**
```text
10
.#####....
...####.##
##......##
###.###...
###...###.
##..##....
##.#######
##....##.#
#####..#.#
######...G
```

터미널을 열고 코드가 다 모여있는 (현재 `6week`) 폴더에서 다음 컴파일 명령어를 입력합니다.

```bash
# 관련 c파일 모두 연결해서 빌드 (miro_app 이라는 파일로 추출)
gcc -o miro_app miro.c stack.c elemchar.c

# 방금 만든 파일 실행 (키보드로 맵을 치는 대신, 이미 텍스트파일에 담긴 input.txt를 먹인다.)
./miro_app < input.txt
```

이제 프로그램이 실행되고, 엔터를 누를 때마다 어떻게 미로의 길이 탐색되는지 눈으로 확인하며 학습해 보세요! 🤩

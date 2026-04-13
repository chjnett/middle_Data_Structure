# 📚 자료구조 핵심 개념 완벽 정리 가이드 (2~5주차)

이 문서는 C언어를 이용한 자료구조 기초부터 스택까지의 모든 소스 코드를 함수 단위로 상세히 분석하고, 프로그램의 아키텍처와 핵심 원리를 정리한 **통합 학습 가이드**입니다. 이 문서 하나만으로도 실습 코드 전체를 깊이 있게 이해할 수 있습니다.

---

## 📅 2주차: 동적 메모리 할당과 문자열 관리
**목표:** 런타임에 데이터 크기에 맞춰 메모리를 쓰고 지우는 '힙(Heap) 관리'의 기초를 배웁니다.

### 1. 코드 상세 분석 (`02week.c`)

#### A. 동적 할당의 정석 (`get_next`)
```c
char* get_next() {
    char buf[20];
    if (scanf("%19s", buf) != 1) return NULL;

    //strlen(buf)+1: 실제 글자수 + 널 문자(\0) 공간을 힙에 확보
    char* chptr = (char*)malloc((strlen(buf) + 1) * sizeof(char));
    
    //strncpy: 임시 버퍼의 내용을 안전하게 복사 (깊은 복사)
    strncpy(chptr, buf, strlen(buf) + 1);
    return chptr; 
}
```
*   **분석**: 사용자가 입력한 길이에 맞춰 정확한 크기를 할당하여 메모리 효율을 극대화합니다. `char* numbers[100]` 배열은 이 함수가 반환한 **주소값**들만 보관합니다.

#### B. 데이터 이동 (Shifting) 로직
배열의 크기는 고정되어 있으므로, 중간에 데이터를 넣거나 뺄 때는 나머지 요소들을 이동시켜야 합니다.

**1. 중간 삽입 (`insert_list`)**
```c
void insert_list(int pos, char* val) {
    // 1. pos 위치부터 맨 끝까지의 데이터를 뒤로 한 칸씩 이동
    for (int k = size - 1; k >= pos; k--) {
        numbers[k + 1] = numbers[k]; 
    }
    // 2. 확보된 빈 자리에 새로운 값 삽입
    numbers[pos] = val; 
    size++; // 전체 크기 증가
}
```
*   **분석**: 새로운 공간을 만들기 위해 데이터를 **뒤에서부터** 미는 것이 핵심입니다. 앞에서부터 밀면 데이터가 덮어씌워져 유실됩니다.

**2. 삭제 로직 (`delete_list`)**
```c
char* delete_list(int pos) {
    char* saved = numbers[pos]; // 삭제할 주소 미리 보관 (나중에 free 용도)

    // pos 다음부터 끝까지의 데이터를 앞으로 한 칸씩 당김
    for (int k = pos; k < size - 1; k++) {
        numbers[k] = numbers[k + 1]; 
    }
    size--; // 전체 크기 감소
    return saved; // 메인에서 메모리를 해제할 수 있도록 주소 반환
}
```
*   **분석**: 빈 공간을 메우기 위해 데이터를 **앞으로** 당깁니다.
*   **의미**: 배열 자료구조의 특징인 '연속된 메모리'를 유지하기 위한 필수 작업입니다. 데이터가 많을수록 이동 비용이 커지며 이는 $O(n)$의 시간 복잡도를 가집니다.

### 2. 아키텍처 흐름도 (데이터 생명주기)
배열 안에 문자열 자체를 넣는 게 아니라, **"주소"만 보관**한다는 점이 핵심입니다.
```mermaid
graph TD
    User(["👤 사용자 입력 (예: 'Apple')"]) --> Buf["20칸짜리 임시 버퍼 (buf) 에 일단 저장"]
    Buf --> Malloc{"🤔 몇 글자인가? (strlen+1)"}
    
    Malloc -- "6바이트 공간 완성!" --> Heap["📦 힙(Heap) 영역 내 전용 메모리 할당"]
    Heap --> Copy["strncpy: buf의 'Apple'을 힙 공간으로 복사"]
    
    Copy --> PointerArr["🗂 포인터 배열 (numbers)"]
    PointerArr -. "나는 주소만 갖고 있을게!" .-> Heap
    
    subgraph "데이터 밀기/당기기 연산"
    Insert["삽입 연산 (insert_list)"] --> PushBack["👉 기존 데이터들을 [뒤]로 한 칸씩 밀어냄"]
    Delete["삭제 연산 (delete_list)"] --> PullFront["👈 빈 공간을 채우기 위해 [앞]으로 당김"]
    end
    
    Delete --> Free["🗑 삭제된 주소는 버리지 말고 꼭 free() 로 해제!"]
```

---

## 📅 3주차: ADT(추상 데이터 타입)와 집합 연산
**목표:** 데이터와 연산을 하나의 구조체로 묶어 관리(캡슐화)하고, 모듈화된 설계를 구현합니다.

### 1. 코드 상세 분석

#### A. 구조체 기반 ADT (`arrlist.h`)
```c
typedef struct {
    int size;          // 리스트의 현재 상태(개수)
    int array[100];    // 실제 데이터 저장소
} arrlist_t;
```
*   **분석**: `size`를 구조체 안에 넣어 리스트마다 각자의 크기를 독립적으로 관리할 수 있게 합니다.

#### B. 집합 연산 알고리즘 (`week3hw.c`)
리스트의 기본 연산인 `find`와 `add_list`를 조합하여 집합을 구현합니다.

**1. 중복 제거 (`list_to_set`)**
```c
void list_to_set(arrlist_t *listp, arrlist_t *setp) {
  init_list(setp, 0); // 결과를 담을 집합 초기화
  for (int i = 0; i < len(listp); i++) {
    int val = get_at(listp, i);
    // 결과 집합(setp)에 현재 값(val)이 없다면 추가
    if (find(setp, val) == -1) {
      add_list(setp, val);
    }
  }
}
```
*   **분석**: 배열에 데이터를 무조건 넣지 않고, `find`를 통해 검색 후 존재하지 않을 때(`-1`)에만 `add_list`를 수행함으로써 "집합엔 중복이 없다"는 논리를 구현합니다.

**2. 합집합 (`hap`)**
```c
void hap(arrlist_t *set1, arrlist_t *set2, arrlist_t *result) {
  init_list(result, 0);
  // 1. 첫 번째 집합(set1)의 원소를 무조건 모두 넣음
  for (int i = 0; i < len(set1); i++) add_list(result, get_at(set1, i));

  // 2. 두 번째 집합(set2)의 원소 중 결과에 없는 것만 넣음
  for (int i = 0; i < len(set2); i++) {
    int val = get_at(set2, i);
    if (find(result, val) == -1) add_list(result, val);
  }
}
```

**3. 교집합 (`gyo`)**
```c
void gyo(arrlist_t *set1, arrlist_t *set2, arrlist_t *result) {
  init_list(result, 0);
  for (int i = 0; i < len(set1); i++) {
    int val = get_at(set1, i);
    // set1의 원소 중 set2에도 속한(find가 -1이 아닌) 원소만 추가
    if (find(set2, val) != -1) {
      add_list(result, val);
    }
  }
}
```

**4. 차집합 (`cha`)**
```c
void cha(arrlist_t *set1, arrlist_t *set2, arrlist_t *result) {
  init_list(result, 0);
  for (int i = 0; i < len(set1); i++) {
    int val = get_at(set1, i);
    // set1의 원소 중 set2에 속하지 않는(find가 -1인) 원소만 추가
    if (find(set2, val) == -1) {
      add_list(result, val);
    }
  }
}
```

### 2. 아키텍처 흐름도 (모듈화와 집합 로직)
여러 소스 파일이 각자의 역할만 충실히 수행하도록 나누는 **모듈화**의 정석을 보여줍니다.
```mermaid
graph TD
    subgraph "설계도 (Interface)"
        H["📄 arrlist.h<br/>(리스트의 모양과 기능 이름표 모음)"]
    end
    
    subgraph "공장 (Implementation)"
        C["⚙️ arrlist.c<br/>(add, find 등 실제 기능이 작동하는 공장)"]
        H -. "나를 참고해서 만들어!" .-> C
    end
    
    subgraph "매장 (Application)"
        M["🏪 week3hw.c<br/>(우리가 직접 쓰는 메인 프로그램)"]
        H -. "어떤 기능이 있는지 메뉴판 확인" .-> M
        C -- "실제 기능 제공" --> M
    end
    
    M --> Logic{"중복인가? (find 활용)"}
    Logic -- "-1 (없다)" --> Add["✅ 집합에 추가 (add_list)"]
    Logic -- "인덱스 반환 (있다)" --> Reject["🚫 무시 (중복 방지)"]
```

---

## 📅 4주차: 데이터 추상화를 통한 범용 시스템
**목표:** 자료구조가 다루는 데이터 타입(`elem_t`)을 분리하여 동일한 리스트 엔진으로 다양한 데이터를 처리합니다.

### 1. 코드 상세 분석

#### A. `elem_t`를 이용한 결합도 완화
```c
// elem.h 에서 좌표 구조체를 elem_t로 정의
typedef coord* elem_t;

// arrlist.c 는 elem_t가 좌표인지 정수인지 모르고 연산 수행
int find(arrlist_t* listp, elem_t e) {
    for (int i = 0; i < listp->size; i++) {
        if (compare(listp->array[i], e) == 0) return i; 
    }
    return -1;
}
```
*   **분석**: 리스트는 실제 비교 로직을 `compare` 함수에 맡깁니다(위임). 이를 통해 리스트 코드를 수정하지 않고 다양한 데이터 타입에 대응할 수 있습니다.

#### B. 데이터 간의 비교 분리 (`elemcoord.c` 선언)
구체적인 데이터 구조(`coord`)를 아는 유일한 파일인 `elemcoord.c`에서 실제 값들을 까보고 비교 로직을 수행합니다.
```c
// elemcoord.c (구체적인 비교 규약 제공)
int compare(elem_t lhs, elem_t rhs) {
    // 1순위: 행(row)을 먼저 비교합니다.
    if (lhs->r > rhs->r) return 1;
    if (lhs->r < rhs->r) return -1;
    
    // 2순위: 행이 같다면 열(col)을 비교합니다.
    if (lhs->c > rhs->c) return 1;
    if (lhs->c < rhs->c) return -1;
    
    // 모든 조건이 다 틀렸다면 행과 열이 정확히 일치한다는 뜻입니다.
    return 0; 
}
```
*   **역할 및 원리 상세 분석**:
    1.  **우선순위 비교 (행 우선 방식)**: 위에서부터 아래로 조건을 탄다는 점이 중요합니다. `lhs->r > rhs->r` 에서 결론이 나면 바로 `1`을 리턴해버리고, 행이 같을 때만 열 비교 단계로 넘어갑니다.
    2.  **규격화된 반환값 (`1`, `0`, `-1`)**: 단순히 '동일하다/아니다'를 넘어 크기 정보도 제공합니다. C언어 표준 라이브러리인 `strcmp()` 등과 동일한 디자인 설계입니다.
        *   `1`: 왼쪽(lhs)이 더 크다
        *   `-1`: 오른쪽(rhs)이 더 크다
        *   `0`: 서로 완전히 일치한다 (집합에서 **중복된 데이터**로 판단되는 순간)
    3.  **데이터 무관성(Agnostic) 지향 (핵심!)**: `arrlist.c` 안에 있는 `find` 함수는 이 값들의 내용물이 "게임을 위한 좌표" 인지, "학생들의 국영수 성적" 인지 전혀 모릅니다. 오로지 이 `compare` 함수가 `0`을 뱉으면 **"아, 똑같은 데이터구나!"** 하고 판단할 뿐입니다. 자료구조 핵심 로직과 데이터의 의미를 완벽하게 분리해낸(Decoupling) 우수한 설계입니다.

#### C. 데이터 시각화 (`main.c`)
리스트 내부의 1차원 데이터들을 가져와 2차원 공간(10x10 격자)에 찍어 시각화합니다.
```c
void show_board(arrlist_t* listp) {
    char board[10][10];
    
    // 1. 처음엔 모두 빈 칸('.') 으로 초기화
    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 10; j++) board[i][j] = '.';

    // 2. 리스트에 저장된 좌표 정보(r, c)를 바탕으로 데이터 찍기
    for (int i = 0; i < len(listp); i++) {
        elem_t e = get_at(listp, i);
        // 범위를 벗어나지 않는다면 보드에 좌표 번호(일의 자리) 기록
        if (e->r >= 0 && e->r < 10 && e->c >= 0 && e->c < 10) {
            board[e->r][e->c] = (e->n % 10) + '0'; 
        }
    }
    // 3. printf로 보드 출력 (생략됨)
}
```
*   **분석**: `get_at` 함수로 추상화된 요소를 계속 꺼내온 뒤, `main.c`에서는 자신이 가진 `coord`라는 지식을 이용해 화면에 그래픽으로(텍스트 기반 GUI) 나타냅니다.

### 2. 아키텍처 흐름도 (데이터 추상화 시스템)
리스트는 내용물을 모릅니다! `compare`라는 통역사에게 판단을 맡길 뿐입니다.
```mermaid
graph TD
    subgraph "데이터 영역 (해석가)"
        E["💡 elem.h (elem_t = coord*)"]
        EC["🔍 elemcoord.c (구체적인 비교 로직)"]
    end
    
    subgraph "알고리즘 영역 (블라인드 테스트)"
        A["🧠 arrlist.c<br/>자료구조의 핵심 기능 수행.<br/>(데이터 내용엔 절대 관심 없음)"]
    end
    
    subgraph "메인 실행 영역 (지휘자)"
        MA["🎬 main.c<br/>데이터를 받아 보드에 그림을 그림"]
    end
    
    MA -- "1. 나 이거 리스트에 넣을래" --> A
    A -- "2. 이 두 개 같은 데이터야?" --> EC
    EC -- "3. (compare 결과) 응, 똑같은 애야 (0 반환)" --> A
    A -- "4. 그래? 그럼 안 넣을게 (중복 방지)" --> MA
    
    MA --> Board["🗺 10x10 보드판 좌표 번호 시각화 출력 완료"]
```

---

## 📅 5주차: 동적 스택(Stack)과 수식 계산
**목표:** LIFO(후입선출) 원리와 메모리 자동 확장 로직을 이해하고 이를 알고리즘에 적용합니다.

### 1. 코드 상세 분석

#### A. 동적 확장(`realloc`) 설계 (`stack.c`)
```c
void push(Stack *s, elem_t item) {
    if (s->top == s->capacity) { // 스택이 꽉 찼다면
        s->capacity *= 2; // 용량을 2배로 확장
        s->data = (elem_t*)realloc(s->data, s->capacity * sizeof(elem_t));
    }
    s->data[(s->top)++] = item;
}
```
*   **분석**: 고정 크기 배열의 한계를 극복하기 위해 `realloc`을 사용합니다. 이는 현대적인 프로그래밍 언어의 `List`나 `Vector` 구현 방식의 기초입니다.

#### B. 후위 표기식 계산 처리 (`eval.c`)
후위 표기식(피연산자 피연산자 연산자)에서는 식의 뒤로 갈수록 괄호나 복잡한 계산이 해결됩니다. 스택의 후입선출 구조가 가장 최적입니다.
```c
// eval.c의 핵심 루프
while (scanf("%s", token) == 1 && strcmp(token, "end") != 0) {
    // 1. 토큰이 숫자일 경우 -> 스택에 임시 저장
    if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
        push(&s, atof(token)); // 문자열을 숫자로 변환
    } 
    // 2. 토큰이 연산자일 경우 -> 앞선 2개의 숫자를 꺼내와서 계산
    else {
        rhs = pop(&s); // 주의! 나중에 들어간 값이 '오른쪽' 피연산자
        lhs = pop(&s); // 먼저 들어간 값이 '왼쪽' 피연산자
        
        if (token[0] == '+') push(&s, lhs + rhs);
        else if (token[0] == '-') push(&s, lhs - rhs);
        else if (token[0] == '*') push(&s, lhs * rhs);
        else if (token[0] == '/') push(&s, lhs / rhs);
    }
}
```

#### C. 후위 표기식을 중위 표기식으로 변환 (`convert.c`)
스택에 숫자가 아닌 **문자열**을 담게 설정(`typedef char* elem_t`)하면, 식 자체를 만들 수 있습니다.
```c
// convert.c의 핵심 변경점
if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
    push(&s, strdup(token)); // 숫자를 복제한 '문자열'을 넣음
} 
else {
    rhs = pop(&s); 
    lhs = pop(&s); 
    
    // (A + B) 형태의 새로운 문장을 담을 배열 할당
    char* buf = (char*)malloc(strlen(lhs) + strlen(rhs) + 10);
    sprintf(buf, "(%s %s %s)", lhs, token, rhs); 
    
    push(&s, buf); // 다시 수식 덩어리를 스택에 넣음
}
```
*   **분석**: `elem_t`의 자료형만 바꾸고 스택의 구조(`push`, `pop`, `realloc` 로직)를 100% 동일하게 재활용함으로써, 완전히 다른 두 가지 문제(수학적 수식 계산 vs 문자열 포맷팅)를 해결한 우수한 사례입니다.

### 2. 아키텍처 흐름도 (LIFO 스택과 확장)
후위 표기식(피연산자 피연산자 연산자)을 만났을 때 스택이 어떻게 반응하는지 보여줍니다.
```mermaid
graph TD
    Input["✍️ 수식 토큰 읽기 (예: '1 2 +')"] --> Tokenizer["가장 앞의 덩어리 하나 가져옴"]
    
    Tokenizer --> Check{"이게 숫자야, 연산자야?"}
    Check -- "숫자 (1, 2)" --> Push["📥 일단 스택 깊숙이 보관 (Push)"]
    Push --> Tokenizer
    
    Check -- "연산자 (+)" --> Pop["📤 스택에서 가장 최근 숫자 2개 꺼내기 (Pop)"]
    Pop --> Calculate["🧮 방금 꺼낸 두 개로 계산 (1 + 2)"]
    Calculate --> ResultPush["📥 계산 결과(3)를 다시 스택에 넣기"]
    ResultPush --> Tokenizer
    
    subgraph "스택 메모리 동적 확장 시스템"
        PushCheck{"스택 방이 꽉 찼나요? (is_full)"}
        PushCheck -- YES --> Realloc["🔧 capacity 2배 확장! (realloc)"]
    end
    Push -. "넣기 전에 항상 확인" .-> PushCheck
```

```

---

## 📅 6주차: 스택을 활용한 미로 탐색 (DFS)
**목표:** 스택(Stack)을 응용하여 갈림길을 기억하고, 막힌 길에서 되돌아올 수 있는 깊이 우선 탐색(DFS, Depth-First Search) 알고리즘을 구현합니다.

### 1. 코드 상세 분석

#### A. 미로 탐색과 방문 기록 (`find_miro`)
탐색 스택(`s`)에서 현재 위치를 꺼내어 목표 지점인지 확인하고, 갈 수 있는 이웃 길들을 전부 스택에 밀어 넣습니다(Push).
```c
// miro.c의 핵심 탐색(DFS) 루프
while (!is_empty(&s)) {
    here = pop(&s); // 가장 최근에 발견한 이웃 길로 이동 (LIFO)

    if (maze[here.r][here.c] == GOAL) {
        printf("성공\n");
        return 1;
    }

    maze[here.r][here.c] = PATH; // 방금 지나간 길은 '+' 로 지도에 표시
    push(&path, here); // 실제 지나온 궤적을 'path' 스택에 순서대로 기록
    push_next(&s, here, maze, sz); // 상하좌우 갈 수 있는 길들을 탐색 스택에 넣음
}
```
*   **분석**: `path` 스택은 **"내가 지금 서있는 곳까지 걸어온 실제 발자취"** 만 보관하고, 메인 스택(`s`)은 **"앞으로 가봐야 할 잠재적인 갈림길 후보들"** 을 기억하는 역할을 나눈 것이 핵심입니다.

#### B. 막다른 길과 백트래킹(Backtracking)
막다른 길에 도달하면, 스택(`s`)에서 꺼낸 '다음 탐색 후보지'가 내가 방금 서 있던 곳과 인접하지 않게 됩니다(갑자기 텔레포트한 것처럼 됨).
```c
if (!is_empty(&path)) {
    elem_t prev = peek(&path);
    // 방금 전 경로(prev)와 현재 갈 후보지(here)가 서로 붙어있지 않다면 (막다른 길 도착)
    if (!is_neighbor(prev, here)) {
        // 후보지와 이어지는 교차로가 나올 때까지 path 스택을 팝하며 후진 (Backtrack)
        while (!is_empty(&path) && !is_neighbor(peek(&path), here)) {
            elem_t back = pop(&path);
            maze[back.r][back.c] = VISIT; // 잘못 들어와서 되돌아나온 길을 '0'으로 영구 마킹
        }
    }
}
```
*   **분석**: 방금 전까지 직진하다가 벽에 막혔다면, 예전에 지나친 교차로로 다시 돌아가서 다른 길을 시도해야 합니다. 이 로직이 바로 DFS 알고리즘의 꽃이라 불리는 **백트래킹(Backtracking)** 입니다.

#### C. 갈림길 스택 집어넣기 (`push_next`)
현재 위치에서 상하좌우 4방향을 검사하여 이동할 수 있는지 판별합니다.
```c
void push_next(Stack *sp, elem_t here, char (*maze)[MAZE_SIZE], int sz) {
    int dr[] = {-1, 0, 1, 0}; // 상, 좌, 하, 우
    int dc[] = {0, -1, 0, 1};

    for (int i = 0; i < 4; i++) {
        int nr = here.r + dr[i];
        int nc = here.c + dc[i];
        
        // 보드 범위를 벗어나지 않고, 도로('.')나 목적지('G')라면 스택에 담기
        if (nr >= 0 && nr < sz && nc >= 0 && nc < sz) {
            if (maze[nr][nc] == ROAD || maze[nr][nc] == GOAL) {
                elem_t next = {nr, nc};
                push(sp, next);
            }
        }
    }
}
```

### 2. 아키텍처 흐름도 (2-Stack 미로 탐색 DFS)
"앞으로 갈 길"을 담는 스택과 "내가 걸어온 길"을 담는 스택이 협력하는 과정입니다.
```mermaid
graph TD
    Start["🏁 미로 입구에서 시작"] --> sPush["1️⃣ 탐색 스택(s)에 현재 위치 쑤셔넣기"]
    sPush --> MainLoop["2️⃣ 탐색 스택에서 하나 꺼내기 (pop)"]
    
    MainLoop --> GoalCheck{"이곳이 목적지('G')인가?"}
    GoalCheck -- YES --> Success["🎉 탈출 성공! 프로그램 종료"]
    
    GoalCheck -- NO (일반 길) --> PathCheck{"방금 전 위치와 이어진 길인가?"}
    PathCheck -- YES --> MarkPath["3️⃣ 경로 스택(path)에 발자취 하나 기록"]
    
    PathCheck -- NO (길이 끊겨 옛날 갈림길로 순간이동함) --> Backtrack["⚠️ 막다른 골목에서 후진 (Backtrack!)<br/>경로 스택(path)을 하나씩 꺼내며<br/>잘못 온 길을 '0'으로 영구 마킹"]
    Backtrack --> MarkPath
    
    MarkPath --> SearchNext["4️⃣ 내 상하좌우 4방향을 탐색"]
    SearchNext --> PushNeighbor["갈 수 있는 길('.', 'G')을 찾아<br/>탐색 스택(s)에 다시 넣기"]
    PushNeighbor --> MainLoop
```

---

## ⚠️ 실습 시 주의해야 할 공통 실수 (Common Pitfalls)

1.  **메모리 관리**: `malloc`/`realloc` 결과가 `NULL`인지 항상 확인해야 안전합니다. 또한, 프로그램 종료 전 `free_list`를 통해 모든 힙 공간을 반환해야 합니다.
2.  **데이터 복사 방식**: 포인터만 복사하면 원본이 바뀔 때 값이 깨집니다(`Shallow Copy`). `strncpy`나 `strdup`을 써서 새로운 공간에 내용을 복제(`Deep Copy`)해야 합니다.
3.  **스택 연산 순서**: 계산기 스택에서 꺼낸 값이 이항 연산의 **오른쪽** 피연산자(`rhs`)임을 주의하세요. (예: `lhs / rhs`)
4.  **좌표의 x, y 와 배열의 r, c 혼동**: 미로나 보드판 문제를 풀 때, 첫 번째 인자는 배열의 행(`r`, 세로 위치, y)이고 두 번째 인자는 열(`c`, 가로 위치, x)입니다. 이를 헷갈리면 배열 인덱스 바운드 에러가 잦습니다.

---

## 🛠 코드 빌드 가이드

*   **2주차**: `gcc 02week.c -o week2`
*   **3주차**: `gcc arrlist.c week3hw.c -o week3`
*   **4주차**: `gcc arrlist.c elemcoord.c main.c -o week4`
*   **5주차**: `gcc stack.c eval.c -o eval` (Basic) / `gcc stack.c convert.c -o convert` (Challenge)
*   **6주차**: `gcc miro.c stack.c elemchar.c -o miro` 후 `./miro < input.txt` 로 파일 리다이렉션 실행

---

이 가이드를 통해 자료구조의 설계 철학(추상화, 캡슐화)과 데이터 흐름 제어(Backtracking 등) 능력을 한 번에 키울 수 있습니다. 각 파일의 소스 코드와 대조하며 핵심 로직을 마스터하세요!

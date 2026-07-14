# 3단계 리팩토링 계획 — `stack[10]`을 이름 있는 구조체로 교체

`docs/plan.md` 3단계의 세부 실행 계획이다. 목표는 동일: **관찰 가능한 동작(화면 출력,
입력 검증, PASS/FAIL 결과)을 한 글자도 바꾸지 않고**, 부품 선택 상태를 담는 자료구조만
`int stack[10]` 배열 + `QuestionType` 인덱스에서 이름 있는 필드로 바꾼다.

## 현재 상태 확인

`stack[]`은 `assmblyCar.h`에 `extern int stack[10];`로 선언되어 있고, 실제로 채워지는
칸은 `QuestionType`의 앞 4개 값(`CarType_Q`, `Engine_Q`, `brakeSystem_Q`,
`SteeringSystem_Q`)뿐이다. `Run_Test`는 데이터 저장용이 아니라 `main()`의 `step`
상태 값으로만 쓰이므로, 배열 크기를 10으로 잡아둔 것 자체가 실제로 필요한 4칸보다
훨씬 크다.

사용처는 두 파일뿐이다.
- `assmblyCar.cpp`: 선언(1곳), `select*` 4개 함수의 대입(4곳),
  `checkViolation()`/`runProducedCar()`의 조건식·출력 분기(약 20곳).
- `assemblyCar_Test.cpp`: 각 테스트의 `SetUp()`과 테스트 본문에서 값을 채우는 대입/
  비교 (약 60곳, 전체 테스트 파일에 걸쳐 있음).

`QuestionType`은 `main()`의 단계 전이(`step`)에도 쓰이므로 이번 단계에서 없애지 않는다.
없어지는 것은 "부품 값을 `QuestionType` 인덱스로 배열에 저장하는 방식" 뿐이다.

## 새 자료구조 설계

`assmblyCar.h`에 다음 구조체를 추가하고, 전역 `stack[10]`을 이 구조체 하나로 교체한다.

```cpp
struct CarConfig
{
    int carType;
    int engine;
    int brakeSystem;
    int steeringSystem;
};

extern CarConfig g_carConfig;
```

- 필드 타입은 기존과 동일하게 `int`로 유지한다 (enum 타입으로 바꾸는 것은 이번 단계
  범위 밖 — 필요하면 별도 단계로 분리).
- 전역 변수명은 `stack`이 자료구조를 오도할 수 있어(스택처럼 push/pop 하지 않음)
  `g_carConfig`로 바꾼다. 전역 변수라는 것을 알 수 있도록 `g_` 접두사를 쓴다.
- `QuestionType` enum은 그대로 두되, 배열 인덱스로 쓰이지 않으므로 4개 부품 관련 값과
  `Run_Test`의 역할(= "지금 몇 번째 질문 단계인가")만 남는다.

### `QuestionType` → 필드 매핑

| 기존 `stack[...]` | 새 필드 |
| --- | --- |
| `stack[CarType_Q]` | `g_carConfig.carType` |
| `stack[Engine_Q]` | `g_carConfig.engine` |
| `stack[brakeSystem_Q]` | `g_carConfig.brakeSystem` |
| `stack[SteeringSystem_Q]` | `g_carConfig.steeringSystem` |

이 표가 이번 단계 전체를 관통하는 유일한 변환 규칙이다. 즉 "기계적 치환"이며 로직
변경은 없다.

## 변경 대상 목록

### 1. `assmblyCar.h`
- `extern int stack[10];` 제거, 위 `struct CarConfig` 정의와
  `extern CarConfig g_carConfig;` 추가.
- 함수 선언부(`selectCarType` 등)는 시그니처 변경이 없으므로 그대로 둔다.

### 2. `assmblyCar.cpp`
- `int stack[10];` → `CarConfig g_carConfig;` (값 초기화 없이 정적 전역이므로 기존과
  동일하게 0으로 zero-initialize된다 — 동작 변화 없음).
- `selectCarType`/`selectEngine`/`selectbrakeSystem`/`selectSteeringSystem`: 매핑
  표에 따라 대입문 좌변만 교체 (`stack[CarType_Q] = answer;` →
  `g_carConfig.carType = answer;` 등).
- `checkViolation()`: 5개 조건식의 `stack[...]` 참조를 매핑 표대로 교체. 조건 판단
  순서와 반환 문자열은 그대로 둔다.
- `runProducedCar()`: `stack[Engine_Q] == BROKEN_ENGINE` 및 이어지는 12개 출력 분기의
  `stack[...]` 참조를 매핑 표대로 교체.
- `main()` 안에서는 `stack[]`을 직접 참조하지 않으므로(항상 `select*` 함수를 통해서만
  씀) 이 파일에서 추가로 손댈 곳은 없다.

### 3. `assemblyCar_Test.cpp`
- 모든 `AssemblyCarTest`/`Constraint1Test`/`Constraint2Test`의 `SetUp()`에 있는
  `memset(stack, 0, sizeof(stack));`를
  `g_carConfig = CarConfig{};`로 교체 (전체 필드를 0으로 재설정 — 동작 동일).
- 테스트 본문의 `stack[CarType_Q] = X;` 형태 대입과
  `EXPECT_EQ(stack[CarType_Q], X);` 형태 비교를 매핑 표대로 전부 치환한다.
  (`assemblyCar_Test.cpp` 안에서만 약 60곳, 다른 로직 변경 없음.)
- 치환은 전부 아래 4가지 패턴에 대한 단순 문자열 치환으로 끝난다 (파일 전체
  `replace_all`):
  - `stack[CarType_Q]` → `g_carConfig.carType`
  - `stack[Engine_Q]` → `g_carConfig.engine`
  - `stack[brakeSystem_Q]` → `g_carConfig.brakeSystem`
  - `stack[SteeringSystem_Q]` → `g_carConfig.steeringSystem`
  - (별도) `memset(stack, 0, sizeof(stack));` → `g_carConfig = CarConfig{};`

### 4. 문서
- `CLAUDE.md`의 "Architecture" 절이 `stack[10]` 배열 인덱싱을 명시적으로 설명하고
  있으므로(37, 44번 줄), 3단계 완료 후 `g_carConfig` 구조체 기반 설명으로 갱신한다.
  이 문서 갱신은 3단계 커밋에 포함하거나 바로 다음 커밋으로 분리 — 어느 쪽이든 3단계
  머지 전에는 끝내야 문서와 코드가 어긋나지 않는다.

## 진행 순서 (그대로 실행 가능한 체크리스트)

1. `assmblyCar.h`에 `CarConfig` 구조체 추가, `stack` 선언 제거.
2. `assmblyCar.cpp`에서 전역 정의와 4개 `select*` 함수의 대입문 교체.
3. `assmblyCar.cpp`의 `checkViolation()`/`runProducedCar()` 조건식·출력 분기 교체.
4. 이 시점에서 `assmblyCar.cpp` 단독으로 컴파일 에러가 없는지 확인 (테스트 파일은
   아직 옛 `stack[]`을 참조하므로 Debug 빌드는 실패하는 게 정상 — Release 빌드로
   먼저 확인 가능).
5. `assemblyCar_Test.cpp`의 `SetUp()` 4곳과 본문 60여 곳을 매핑 표대로 일괄 치환.
6. Debug 빌드로 전체 컴파일 + `RUN_ALL_TESTS()` 실행, 기존 테스트가 전부 그대로
   통과하는지 확인 (테스트 이름/검증 내용은 하나도 바뀌지 않으므로 통과/실패 결과가
   달라지면 치환 과정에서 실수가 있었다는 뜻).
7. `CLAUDE.md` Architecture 절의 `stack[10]` 설명을 `CarConfig`/`g_carConfig` 기준으로
   갱신.
8. 커밋.

## 검증 방법

- 컴파일: Debug|x64 빌드가 에러 없이 통과해야 한다 (NuGet gmock 패키지 복원 필요).
- 회귀: `assemblyCar_Test.cpp`의 기존 테스트 스위트 전체가 수정 전과 동일하게
  전부 PASS해야 한다. 테스트 코드 자체의 치환이 매핑 표를 벗어나지 않았는지
  (assert 대상이나 조건이 바뀌지 않았는지) diff로 재확인한다.
- 수동 확인: Release 빌드로 앱을 실행해 세단+콘티넨탈 등 기존에 확인했던 조합들의
  화면 출력이 리팩토링 전과 동일한지 최소 1~2개 시나리오로 눈으로 재확인한다.

## 리스크 및 주의사항

- 이번 단계는 사용처가 60곳 이상으로 다른 단계보다 변경 범위가 넓다. 대신 전부
  "기계적 문자열 치환"이라 로직 실수 여지는 작다 — 치환 규칙을 위 매핑 표 5개로
  한정하고, 그 규칙에서 벗어나는 변경(조건식 순서, 비교 연산자 등)이 생기지 않도록
  주의한다.
- `CarConfig`를 값 타입으로 두었기 때문에 `g_carConfig = CarConfig{};` 같은 구조체
  단위 초기화가 가능하다. 테스트의 `memset(stack, 0, sizeof(stack))`을 그대로
  `memset(&g_carConfig, 0, sizeof(g_carConfig))`로 바꿔도 동작은 같지만, C++ 스타일에
  맞춰 값 초기화(`CarConfig{}`)를 기본으로 하고 memset은 쓰지 않는다.
- 필드를 `enum` 타입(`CarType`, `Engine`, ...)으로 선언하면 더 안전하겠지만, 그러면
  `select*` 함수의 `int answer` 매개변수와 대입 시 암묵적 변환/캐스팅이 필요해지고
  잘못된 입력값(범위 밖 answer)을 그대로 저장하는 기존 동작(예: 검증 실패 후 `continue`
  하므로 실제로는 도달하지 않음)과의 관계를 다시 따져야 한다. 이번 단계 범위를
  "저장 구조 변경"으로 한정하기 위해 필드 타입은 `int`로 유지하고, enum 필드 타입
  전환은 필요 시 별도 단계로 논의한다.

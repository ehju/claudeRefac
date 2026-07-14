# 4단계 리팩토링 계획 — `main()` 루프 분해

`docs/plan.md` 4단계의 세부 실행 계획이다. 목표는 동일: **화면 출력 문구, 에러 메시지,
입력 처리 순서 등 관찰 가능한 동작을 한 글자도 바꾸지 않고**, 250줄 넘게 이어지는
`main()`(assmblyCar.cpp:181-347, `#else`/Release 분기) 하나에 몰려 있는 "화면 출력 /
입력 파싱 / 범위 검증 / 상태 전이"를 역할별로 분리한다.

이 단계는 3단계(`stack[]` → `g_carConfig`)와 서로 독립적이다. `main()`은 `stack[]`을
직접 참조하지 않고 항상 `select*` 함수를 통해서만 값을 쓰므로, 3단계 진행 여부와
무관하게 이번 단계를 진행할 수 있다.

## 현재 `main()`의 구조

한 `while(1)` 안에 다음이 순서대로 섞여 있다.

1. **화면 출력**: `step` 값에 따라 5갈래(`CarType_Q` ~ `Run_Test`)로 분기해 안내 문구를
   출력 (assmblyCar.cpp:182-232), 이후 공통으로 구분선 한 줄을 출력.
2. **입력 읽기/1차 파싱**: `fgets` → `strtok_s`로 개행 제거 → `"exit"` 검사 → `strtol`로
   숫자 변환 → 숫자가 아니면 에러 (assmblyCar.cpp:235-259).
3. **단계별 범위 검증**: `step`마다 다른 min/max를 갖는 5개의 거의 동일한 형태의
   `if (step == X && !(answer >= .. && answer <= ..))` 블록 (assmblyCar.cpp:261-294).
4. **뒤로가기/재시작 처리**: `answer == 0`일 때 `step`을 되돌리거나 처음으로 재시작
   (assmblyCar.cpp:296-308).
5. **상태 전이 및 실행**: `step`별로 해당 `select*` 함수 호출 + 다음 `step` 지정, 또는
   `Run_Test` 단계에서 `runProducedCar`/`testProducedCar` 호출 (assmblyCar.cpp:310-345).

이번 단계에서는 1~3을 함수로 뽑아낸다. 4·5(뒤로가기/재시작/상태 전이 및 실행 디스패치)는
`docs/plan.md` 4단계 범위에 포함되지 않으므로 `main()`에 그대로 둔다 — 범위를
넓히면 위험도가 커지므로 이번 단계는 "출력/파싱/검증의 분리"로 한정한다.

## 설계

새 함수들은 인터랙티브 CLI(`main()`)에서만 쓰이고 `assmblyCar.h`의 공개 API도, 기존
`assemblyCar_Test.cpp`의 테스트 대상도 아니므로, `assmblyCar.h`에 선언을 추가하지 않고
`assmblyCar.cpp`의 `#else`(Release 전용) 블록 안에 `static` 함수로만 추가한다.
**이번 단계는 `assemblyCar_Test.cpp` 변경이 필요 없다.**

### 1. 화면 출력 — `printStepPrompt(int step)`

```cpp
static void printStepPrompt(int step)
{
    if (step == CarType_Q)
    {
        printf(CLEAR_SCREEN);
        printf("        ______________\n");
        // ... (기존 그림/문구 그대로)
    }
    else if (step == Engine_Q)
    {
        // ... (기존 문구 그대로)
    }
    // ... brakeSystem_Q / SteeringSystem_Q / Run_Test 동일하게 그대로 이동
}
```

- assmblyCar.cpp:182-232의 5갈래 `if/else if` 블록 내용을 **문자 그대로** 옮긴다.
- 블록 이후의 공통 구분선(`printf("===============================\n");`,
  assmblyCar.cpp:233)은 모든 단계에 공통이므로 함수 안으로 넣지 않고 `main()`에서
  `printStepPrompt(step)` 호출 직후 그대로 출력한다. (함수 안에 넣어도 동작은 같지만,
  "이 구분선은 프롬프트 내용이 아니라 매 반복마다 찍히는 공통 구분자"라는 원래 구조를
  그대로 보존하기 위해 경계를 여기로 둔다.)

### 2. 입력 읽기/파싱 — `readAnswer`

```cpp
enum class InputResult { Exit, NotANumber, Ok };

static InputResult readAnswer(char* buf, size_t bufSize, int* answerOut)
{
    fgets(buf, (int)bufSize, stdin);

    char* context = nullptr;
    strtok_s(buf, "\r", &context);
    strtok_s(buf, "\n", &context);

    if (!strcmp(buf, "exit"))
        return InputResult::Exit;

    char* checkNumber;
    int answer = strtol(buf, &checkNumber, 10);
    if (*checkNumber != '\0')
        return InputResult::NotANumber;

    *answerOut = answer;
    return InputResult::Ok;
}
```

- assmblyCar.cpp:235-259의 로직을 그대로 옮기되, **메시지 출력은 옮기지 않는다.**
  `"바이바이\n"` 출력과 `break`, `"ERROR :: 숫자만 입력 가능\n"` 출력과 `delay(800);
  continue;`는 `main()`에 그대로 남겨 `readAnswer`의 반환값에 따라 분기한다.
  이렇게 하면 `readAnswer`는 부작용(출력) 없는 순수 파싱 함수가 되고, 출력 순서는
  `main()`이 함수 반환 직후 그대로 처리하므로 실제 표준출력 순서는 바뀌지 않는다.

```cpp
// main() 안에서
InputResult result = readAnswer(buf, sizeof(buf), &answer);
if (result == InputResult::Exit)
{
    printf("바이바이\n");
    break;
}
if (result == InputResult::NotANumber)
{
    printf("ERROR :: 숫자만 입력 가능\n");
    delay(800);
    continue;
}
```

### 3. 단계별 범위 검증 — 표 기반 `isAnswerInRange`

```cpp
struct StepRange
{
    int step;
    int min;
    int max;
    const char* errorMessage;
};

static const StepRange STEP_RANGES[] = {
    { CarType_Q,        SEDAN, TRUCK,         "ERROR :: 차량 타입은 1 ~ 3 범위만 선택 가능" },
    { Engine_Q,         0,     BROKEN_ENGINE, "ERROR :: 엔진은 1 ~ 4 범위만 선택 가능" },
    { brakeSystem_Q,    0,     BOSCH_B,       "ERROR :: 제동장치는 1 ~ 3 범위만 선택 가능" },
    { SteeringSystem_Q, 0,     MOBIS,         "ERROR :: 조향장치는 1 ~ 2 범위만 선택 가능" },
    { Run_Test,         0,     2,             "ERROR :: Run 또는 Test 중 하나를 선택 필요" },
};

static bool isAnswerInRange(int step, int answer, const char** errorMessageOut)
{
    for (const StepRange& range : STEP_RANGES)
    {
        if (range.step != step)
            continue;
        *errorMessageOut = range.errorMessage;
        return answer >= range.min && answer <= range.max;
    }
    return true; // 정의되지 않은 step은 검증 대상이 아님(현재는 발생하지 않음)
}
```

```cpp
// main() 안에서 (기존 5개 if 블록을 대체)
const char* rangeError = nullptr;
if (!isAnswerInRange(step, answer, &rangeError))
{
    printf("%s\n", rangeError);
    delay(800);
    continue;
}
```

- `CarType_Q`가 `SEDAN`(1)을 하한으로 쓰는 것과 나머지 네 단계가 `0`(뒤로가기)을
  하한으로 쓰는 것이 원래 코드와 동일하게 유지된다 — 하한 값 자체를 표에 그대로
  옮길 뿐 의미를 바꾸지 않는다.
- 표의 항목 순서는 기존 `if` 블록 순서(CarType → Engine → brakeSystem →
  SteeringSystem → Run_Test)와 동일하게 두어 diff를 최소화한다.
- 이 표는 `assmblyCar.h`의 4개 부품 enum과 `Run_Test`의 액션 범위(0~2)를 한 곳에서
  볼 수 있게 해준다는 부가 효과가 있지만, 이번 단계의 목적은 "중복 if 반복 제거"이지
  기능 추가가 아니다.

## 변경 후 `main()` 본문 흐름 (요약)

```cpp
int main()
{
    char buf[100];
    int step = CarType_Q;

    while (1)
    {
        printStepPrompt(step);
        printf("===============================\n");
        printf("INPUT > ");

        int answer = 0;
        InputResult result = readAnswer(buf, sizeof(buf), &answer);
        if (result == InputResult::Exit) { printf("바이바이\n"); break; }
        if (result == InputResult::NotANumber) { printf("ERROR :: 숫자만 입력 가능\n"); delay(800); continue; }

        const char* rangeError = nullptr;
        if (!isAnswerInRange(step, answer, &rangeError))
        {
            printf("%s\n", rangeError);
            delay(800);
            continue;
        }

        // 이하 뒤로가기/재시작/상태 전이 및 실행 디스패치는 기존 코드 그대로 유지
        ...
    }
}
```

## 진행 순서 (체크리스트)

1. `printStepPrompt(int step)` 추가 — assmblyCar.cpp:182-232의 5갈래 분기를 그대로
   함수 본문으로 이동. `main()`에서는 `printStepPrompt(step);` 호출 + 공통 구분선
   출력으로 대체.
2. `InputResult` enum과 `readAnswer(...)` 추가 — assmblyCar.cpp:235-259의 로직을
   함수로 이동. `main()`은 반환값에 따라 기존과 동일한 메시지를 출력하도록 분기.
3. `StepRange` 표와 `isAnswerInRange(...)` 추가 — assmblyCar.cpp:261-294의 5개 if
   블록을 표 순회 + 단일 if로 대체.
4. `main()`을 위 "변경 후 본문 흐름"대로 정리하고, 뒤로가기/재시작/상태 전이 블록
   (assmblyCar.cpp:296-345)은 그대로 둔다.
5. Release 빌드로 컴파일 확인 (이 리팩토링은 `#else` 분기만 건드리므로 Debug 빌드/
   테스트 스위트에는 영향이 없어야 한다 — Debug 빌드도 함께 확인해 회귀가 없는지
   본다).
6. 수동 시나리오 테스트로 리팩토링 전후 출력이 동일한지 확인 (아래 검증 방법 참고).
7. 커밋.

## 검증 방법

- **컴파일**: Release|x64, Debug|x64 둘 다 에러 없이 빌드되어야 한다. `main()`을
  건드리는 리팩토링이지만 `_DEBUG` 분기의 테스트용 `main()`(assmblyCar.cpp:173-181)은
  손대지 않으므로 Debug 빌드/`RUN_ALL_TESTS()` 결과에는 원칙적으로 영향이 없어야 한다.
- **회귀(자동)**: `assemblyCar_Test.cpp`의 기존 테스트 스위트가 수정 없이 그대로
  전부 PASS해야 한다 (이번 단계는 테스트 대상 함수를 하나도 건드리지 않는다).
- **회귀(수동, 필수)**: `docs/plan.md`도 명시하듯 이번 단계는 동작 변경 위험이 가장
  크므로, 리팩토링 전/후 바이너리에 **동일한 입력 시퀀스**를 넣어 콘솔 출력을
  줄 단위로 비교한다. 최소한 다음 시나리오를 확인한다.
  - 정상 진행: `1` → `1` → `1` → `1` → `1`(RUN) — 화면 문구, 완성 후 RUN 결과 출력까지.
  - 각 단계에서 범위 밖 값 입력(예: `CarType_Q`에서 `4`, `Run_Test`에서 `3`) → 동일한
    에러 메시지 확인.
  - 숫자가 아닌 입력(`abc`) → `"ERROR :: 숫자만 입력 가능"` 확인.
  - `0` 입력으로 뒤로가기, `Run_Test`에서 `0`으로 처음 화면 재시작.
  - `exit` 입력으로 종료.

## 리스크 및 주의사항

- 이번 단계는 `main()` 자체의 제어 흐름을 바꾸는 것이므로, 다른 단계보다 "겉보기엔
  같아 보이지만 미묘하게 순서가 달라지는" 실수가 나기 쉽다. 특히 `printf("INPUT >
  ");`가 `printStepPrompt` 밖(공통 구분선 출력 다음)에 남아있는지, 구분선 출력이
  각 단계 분기 안이 아니라 분기 밖 공통 위치에 있는지를 diff에서 반드시 확인한다.
- `readAnswer`가 부작용 없는 순수 파싱 함수가 되도록 하고, 사용자에게 보이는 모든
  `printf`는 `main()`에 남긴다 — 그래야 "출력 문구는 절대 옮기지 않는다"는 원칙을
  지키기 쉽다.
- `isAnswerInRange`의 `STEP_RANGES` 표는 `assmblyCar.h`에 이미 있는 enum 최소/최대값
  (`SEDAN`~`TRUCK`, `BROKEN_ENGINE`, `BOSCH_B`, `MOBIS`)을 그대로 참조한다 — 2단계에서
  도입한 enum 비교와 자연스럽게 이어진다.
- `Run_Test` 단계의 범위(0~2)는 부품 enum이 아니라 "뒤로가기/RUN/Test"라는 액션
  선택지이므로, 표에는 넣지만 이 값에 이름을 붙이는 것(예: `RUN_ACTION`,
  `TEST_ACTION` enum 추가)은 이번 단계 범위가 아니다. 필요하면 별도 단계로 논의한다.
- 이번 단계는 `assmblyCar.h`/`assemblyCar_Test.cpp`를 건드리지 않으므로 3단계와
  순서를 바꿔 먼저 진행해도 무방하다.

# assmblyCar.cpp 리팩토링 계획

## 배경

`assmblyCar.cpp`는 차량 타입 → 엔진/제동장치/조향장치 선택 → 실행/테스트로 이어지는
CLI 상태 머신이다. 현재 `select*`, `isValidCheck`, `runProducedCar`, `testProducedCar`,
`delay`는 `assmblyCar.h`에 선언되어 있고 `assmblyCar.cpp`/`assemblyCar_Test.cpp`가
공유하는 구조로 이미 분리되어 있다 ([[project_purpose]] 참고).

이 문서는 그 다음 단계로, `assmblyCar.cpp` 내부 로직 자체의 리팩토링 계획을 정리한다.
**목표는 관찰 가능한 동작(화면 출력, 입력 처리, 실행/테스트 결과)을 그대로 유지하면서
코드 구조만 개선하는 것**이며, 각 단계는 기존 `assemblyCar_Test.cpp` 테스트가 계속
통과하는지로 회귀 여부를 검증한다.

## 현재 코드의 문제점

1. **호환성 규칙 중복 (isValidCheck / testProducedCar)**
   `docs/spec.md`의 제한조건 1·2에 해당하는 5개 조건문이 `isValidCheck()`와
   `testProducedCar()` 두 곳에 똑같이 복사되어 있다 (assmblyCar.cpp:70-89, 142-166).
   규칙이 바뀌면 두 함수를 모두 고쳐야 하고, 하나만 고치면 `runProducedCar()`가 참조하는
   결과와 "Test" 메뉴의 결과가 서로 어긋나는 버그가 생길 수 있다.

2. **매직 넘버로 표현된 부품 코드**
   `stack[]`에 저장되는 답변 값(1/2/3/4)과 출력 메시지 분기(`if (answer == 1)` 등)가
   `selectCarType`/`selectEngine`/`selectbrakeSystem`/`selectSteeringSystem`,
   `runProducedCar`, 메인 루프의 범위 검증(`answer >= 1 && answer <= 3` 등)에 각각
   흩어져 있다. `enum CarType/Engine/brakeSystem/SteeringSystem`이 이미 정의되어 있는데도
   실제 비교/출력 코드는 정수 리터럴을 그대로 쓰고 있어 enum과 리터럴이 어긋날 위험이 있다.

3. **`stack[10]` 전역 배열 + 인덱스로서의 `QuestionType`**
   부품 선택 상태가 이름이 있는 구조체가 아니라 `int stack[10]`과 `enum QuestionType`
   인덱스로 표현되어 있다. 어떤 값이 어떤 의미인지 배열 인덱스를 따라가야만 알 수 있고,
   `Run_Test`까지 포함된 5칸짜리 배열에 4개 부품 값만 채워 넣는 것도 직관적이지 않다.

4. **`main()`의 단일 루프에 화면 출력/입력 파싱/유효성 검사/상태 전이가 모두 혼재**
   (assmblyCar.cpp:185-358) 한 함수가 250줄 넘게 이어지며 "무엇을 출력할지",
   "입력을 어떻게 검증할지", "다음 step을 어떻게 정할지"가 하나의 `while(1)` 안에 섞여
   있다. 새 질문 단계를 추가하거나 검증 규칙을 바꾸려면 이 거대한 함수 전체를 이해해야 한다.

5. **차량 타입 확장에 대한 대비 부족**
   `docs/spec.md` 2절은 "향후에 타입이 더 추가될 수 있다"고 명시한다. 현재는 타입 개수(3)와
   범위 검증(`answer <= 3`), 출력 분기(`if (answer == 1/2/3)`)가 모두 하드코딩되어 있어
   타입 하나를 추가하려면 최소 3곳(선택 검증, `selectCarType` 출력, `isValidCheck`/
   `testProducedCar`/`runProducedCar`의 비교 로직)을 함께 고쳐야 한다.

## 리팩토링 목표

- 제한조건 판정 로직을 한 곳으로 모아 `isValidCheck`와 `testProducedCar`가 같은 판정
  결과를 공유하게 한다 (문제 1).
- 부품 코드 비교/출력에 정수 리터럴 대신 기존 enum(`CarType`, `Engine`, `brakeSystem`,
  `SteeringSystem`)을 일관되게 사용한다 (문제 2).
- 관찰 가능한 동작(프롬프트 문구, 에러 메시지, PASS/FAIL 문구)은 한 글자도 바꾸지 않는다.

## 단계별 계획

### 1단계 — 판정 로직 단일화
- 제한조건 1·2의 5개 조건을 판정하고, 어긴 규칙이 있다면 그 규칙에 해당하는
  실패 사유 문자열까지 함께 돌려주는 단일 판정 함수를 추가한다
  (예: `checkViolation()`이 통과 시 빈 문자열/성공 상태, 위반 시 위반 사유 문자열을 반환).
- `isValidCheck()`는 이 함수의 통과 여부만 사용하도록 재구현한다.
- `testProducedCar()`는 이 함수가 돌려주는 사유 문자열을 그대로 출력하도록 재구현한다.
- 검증: `assemblyCar_Test.cpp`의 `Constraint1Test`/`Constraint2Test`/`AssemblyCarTest`가
  수정 없이 그대로 통과해야 한다.

### 2단계 — 매직 넘버 제거
- `selectCarType`/`selectEngine`/`selectbrakeSystem`/`selectSteeringSystem`,
  `runProducedCar`의 `if (answer == 1)` 류 분기를 `enum` 값과 비교하도록 바꾼다.
- 메인 루프의 범위 검증(`answer >= 1 && answer <= 3` 등)도 각 enum의 최소/최대값 기반으로
  바꾼다.
- 검증: 기존 테스트 + 수동으로 각 단계 입력 범위 경계값(0, 최소값, 최대값, 최대값+1)을
  실행해 에러 메시지가 기존과 동일하게 나오는지 확인한다.

### 3단계 — 선택 상태를 이름 있는 구조체로 교체
- `int stack[10]`을 `struct CarConfig { int carType; int engine; int brakeSystem;
  int steeringSystem; }` 같은 이름 있는 구조체로 교체하는 것을 검토한다.
- `QuestionType`은 "현재 어느 질문 단계인지"를 나타내는 용도로만 남기고, 부품 값 저장에는
  구조체 필드를 사용한다.
- 이 단계는 `stack[]`을 참조하는 모든 지점(assmblyCar.cpp, assemblyCar_Test.cpp)에
  영향을 주므로 테스트 파일도 함께 수정해야 한다. 범위가 커서 별도 커밋으로 분리한다.

### 4단계 — main() 루프 분해
- 각 단계의 "화면 출력"을 `printPrompt(step)` 같은 함수로 뽑아낸다.
- "입력 파싱 + 숫자 검증"을 별도 함수로 뽑아낸다.
- "단계별 범위 검증"을 표 형태(단계별 min/max)로 일반화해 `if (step == X && ...)`
  반복을 줄인다.
- 이 단계는 동작 변경 위험이 가장 크므로, 리팩토링 전후 동일 입력 시퀀스에 대해
  콘솔 출력을 비교하는 수동 확인을 병행한다.

### 5단계 (선택) — 차량 타입 확장 대비
- 위 1~3단계가 끝난 뒤에만 진행한다. 차량 타입/부품 목록을 배열이나 테이블로 표현해
  "타입 추가 시 한 곳만 수정" 구조를 만드는 것을 검토한다. `docs/spec.md`에 명시된
  요구사항이지만 현재 우선순위는 1~4단계 완료 후 재평가한다.

## 진행 순서와 커밋 단위

각 단계는 독립적으로 커밋 가능해야 한다. 1단계와 2단계는 동작 변경이 없는 순수 구조
개선이라 위험이 낮고, 3·4단계는 더 넓은 범위를 건드리므로 각각 별도 커밋/리뷰로 나눈다.
5단계는 신규 요구사항 성격이 강해 별도 논의 후 착수한다.

## 리스크 및 주의사항

- `assmblyCar.cpp`는 Debug(`_DEBUG`)/Release로 `main()`이 완전히 갈라지는 구조이므로,
  로직 함수는 계속 두 분기 밖(공용 영역)에 두어야 테스트 대상에서 빠지지 않는다.
- 화면 출력 문자열(한글 안내 문구, 에러 메시지, PASS/FAIL 문구)은 이번 리팩토링 범위가
  아니므로 리터럴 그대로 유지한다.
- 각 단계 완료 후 `assemblyCar_Test.cpp`의 기존 테스트가 전부 통과하는지 확인하고,
  구조 변경으로 테스트 접근 방식 자체가 바뀌는 3단계는 테스트 코드도 함께 갱신한다.

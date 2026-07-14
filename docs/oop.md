# assmblyCar.cpp 객체지향 전환 계획

## 배경

`docs/plan.md`의 1·2·4단계(판정 로직 단일화, 매직 넘버 제거, `main()` 루프 분해)는
이미 적용되었다. 3단계(`stack[10]` → 이름 있는 구조체 `g_carConfig`)는 `docs/step3.md`에
계획만 세워져 있고 아직 코드에는 반영되지 않은 상태다 (`assmblyCar.h`는 여전히
`extern int stack[10];`를 쓴다).

이 문서는 그 다음 단계로, 지금까지의 절차적(C 스타일) 구조 —
전역 배열 + 자유 함수(`select*`, `isValidCheck`, `runProducedCar`, `testProducedCar`) +
`if/else` 조건 나열 — 를 객체지향 스타일로 재구성하는 계획을 세운다.
**3단계를 별도로 먼저 하지 않고, 이 문서의 1단계가 3단계를 대체·흡수한다** — 데이터를
이름 있는 구조체로만 옮기는 것보다 클래스로 캡슐화하는 것이 최종 목표에 더 가깝기
때문이다. `docs/step3.md`는 이 문서로 대체된 계획으로 간주한다.

지금까지의 모든 단계와 동일하게, **목표는 관찰 가능한 동작(화면 출력 문구, 에러 메시지,
PASS/FAIL 결과)을 한 글자도 바꾸지 않는 것**이다. 다만 이번 전환은 `assemblyCar_Test.cpp`가
현재 전역 `stack[]`을 직접 읽고 쓰는 방식(화이트박스 테스트)에 근본적으로 의존하고
있어서, 이전 1·2·4단계와 달리 **테스트 코드 자체도 함께 다시 작성해야 하는 범위가 크다**는
점을 미리 밝혀둔다.

## 현재 구조의 절차적 특징

1. 상태가 전역 변수(`int stack[10]`)와 전역 인덱스 enum(`QuestionType`)으로 표현된다.
2. 호환성 규칙 5개가 `checkViolation()` 한 함수 안에 `if/else if` 사슬로 나열되어 있다
   (규칙 하나 추가/삭제 시 함수 본문을 직접 편집해야 한다).
3. "부품 선택 + 안내 문구 출력"(`select*`), "조립 결과 판정"(`isValidCheck`,
   `testProducedCar`), "화면 출력"(`printStepPrompt`), "입력 파싱"(`readAnswer`),
   "상태 전이"(`main()`)가 전부 자유 함수/전역 함수로 흩어져 있고, 이들을 하나로 묶는
   단위(객체)가 없다.
4. `assemblyCar_Test.cpp`가 전역 `stack[]`을 직접 조작해 화이트박스 검증을 하므로,
   테스트와 구현이 "전역 배열"이라는 자료구조에 강하게 결합되어 있다.

객체지향 전환의 핵심은 2번(전략 패턴으로 규칙 분리)과 3번(역할별 클래스로 응집),
그리고 1번(상태를 캡슐화된 객체로) 이다.

## 목표 클래스 설계

```
CarConfig            (조립된 부품 상태 값 객체)
CompatibilityRule    (제약조건 1개를 표현하는 추상 인터페이스 — 전략 패턴)
 ├─ SedanContinentalRule
 ├─ SuvToyotaRule
 ├─ TruckWiaRule
 ├─ TruckMandoRule
 └─ BoschPairingRule
RuleBook             (CompatibilityRule 목록을 순회해 첫 위반 사유를 돌려줌)
Car                  (CarConfig + RuleBook을 이용해 select/run/test를 수행)
ConsoleView          (printStepPrompt류 — 화면 출력 전담)
InputReader          (readAnswer/isAnswerInRange류 — 입력 파싱/검증 전담)
AssemblyWizard       (Car + ConsoleView + InputReader를 조합해 main() 루프를 대체)
```

### CarConfig — 값 객체

```cpp
class CarConfig
{
public:
    void setCarType(int v)         { m_carType = v; }
    void setEngine(int v)          { m_engine = v; }
    void setBrakeSystem(int v)     { m_brakeSystem = v; }
    void setSteeringSystem(int v)  { m_steeringSystem = v; }

    int carType() const         { return m_carType; }
    int engine() const          { return m_engine; }
    int brakeSystem() const     { return m_brakeSystem; }
    int steeringSystem() const  { return m_steeringSystem; }

private:
    int m_carType = 0;
    int m_engine = 0;
    int m_brakeSystem = 0;
    int m_steeringSystem = 0;
};
```

- `docs/step3.md`의 `struct CarConfig`(public 필드)와 달리 **필드를 private으로 감춘다.**
  전역 `stack[]`을 없애는 것이 목적이므로, 필드를 public으로 남겨 기계적 치환만 하면
  "배열이 구조체로 바뀌었을 뿐" 캡슐화 이득이 없다. 이 차이가 3단계와 이 문서의
  핵심적인 차이다.
- 값 객체이므로 전역(`g_carConfig`)일 필요가 없다. `Car`가 멤버로 소유한다.

### CompatibilityRule — 전략 패턴으로 규칙 분리

```cpp
class CompatibilityRule
{
public:
    virtual ~CompatibilityRule() = default;
    // 위반이면 사유 문자열을, 통과면 nullptr을 반환
    virtual const char* check(const CarConfig& config) const = 0;
};

class SedanContinentalRule : public CompatibilityRule
{
public:
    const char* check(const CarConfig& c) const override
    {
        if (c.carType() == SEDAN && c.brakeSystem() == CONTINENTAL)
            return "Sedan에는 Continental제동장치 사용 불가";
        return nullptr;
    }
};
// SuvToyotaRule, TruckWiaRule, TruckMandoRule, BoschPairingRule도 동일한 형태
```

- 현재 `checkViolation()`의 5개 `if/else if` 분기를 조건/사유 문자열 1:1로 그대로
  옮긴다 — 조건식과 문자열은 한 글자도 바꾸지 않는다.
- 새 제약조건이 생기면 클래스 하나를 추가하고 `RuleBook`에 등록하는 것으로 끝난다
  (기존에는 `checkViolation()` 본문에 `else if`를 끼워 넣어야 했다).

### RuleBook — 규칙 목록 순회

```cpp
class RuleBook
{
public:
    RuleBook();  // 5개 규칙을 기존 checkViolation()과 동일한 순서로 등록

    const char* checkViolation(const CarConfig& config) const
    {
        for (const auto& rule : m_rules)
        {
            if (const char* reason = rule->check(config))
                return reason;
        }
        return nullptr;
    }

private:
    std::vector<std::unique_ptr<CompatibilityRule>> m_rules;
};
```

- 규칙 순서를 기존 `checkViolation()`과 동일하게 유지해야 한다 — 조건 여러 개가
  동시에 위반되는 조합(예: Sedan + Continental + Bosch브레이크가 아닌 조향)에서 어떤
  사유 문자열이 먼저 반환되는지가 기존 테스트(`TestProducedCar_*_PrintsFailWithReason`)에
  의해 고정되어 있다.

### Car — 조립 상태 + 판정 + 실행/테스트

```cpp
class Car
{
public:
    void selectCarType(int answer);         // 기존 selectCarType()의 출력 로직 포함
    void selectEngine(int answer);
    void selectBrakeSystem(int answer);
    void selectSteeringSystem(int answer);

    bool isValid() const { return m_ruleBook.checkViolation(m_config) == nullptr; }
    void run() const;    // 기존 runProducedCar()
    void test() const;   // 기존 testProducedCar()

private:
    CarConfig m_config;
    RuleBook m_ruleBook;
};
```

- 기존 `select*` 4개 자유 함수, `isValidCheck()`, `runProducedCar()`, `testProducedCar()`의
  본문을 그대로 멤버 함수로 옮긴다 — 출력 문구와 판정 로직은 변경하지 않는다.
- `Car`가 `CarConfig`를 소유하므로 전역 상태가 완전히 사라진다.

### ConsoleView / InputReader — 4단계 산출물의 재배치

- 4단계에서 이미 뽑아낸 `printStepPrompt(int)`, `readAnswer(...)`, `isAnswerInRange(...)`,
  `STEP_RANGES` 표는 로직 변경 없이 각각 `ConsoleView::printStepPrompt(int)`,
  `InputReader::readAnswer(...)`, `InputReader::isAnswerInRange(...)` 멤버 함수로
  옮기기만 하면 된다. 이 두 클래스는 상태가 없거나(`ConsoleView`) 입력 버퍼만 가지므로
  (`InputReader`) 위험이 가장 낮은 부분이다.

### AssemblyWizard — `main()` 루프를 담는 상태 머신 객체

```cpp
class AssemblyWizard
{
public:
    int run();  // 기존 main()의 while(1) 루프 본문

private:
    Car m_car;
    ConsoleView m_view;
    InputReader m_input;
    int m_step = CarType_Q;
};
```

```cpp
// Release 분기의 main()은 얇은 진입점으로 축소된다
int main()
{
    AssemblyWizard wizard;
    return wizard.run();
}
```

- `main()`의 화면 출력/입력 읽기/범위 검증/뒤로가기·재시작/상태 전이 로직을
  `AssemblyWizard::run()` 본문으로 그대로 옮긴다. 제어 흐름과 순서는 바꾸지 않는다.

## 테스트 영향과 대응 방침 (가장 중요한 리스크)

`assemblyCar_Test.cpp`는 현재 전역 `stack[]`을 `SetUp()`과 테스트 본문에서 직접
읽고 쓴다 (`stack[CarType_Q] = SEDAN;`, `EXPECT_EQ(stack[Engine_Q], TOYOTA);` 등,
약 60곳). `CarConfig`의 필드를 private으로 감추고 전역 `stack[]`/`g_carConfig`를
없애면 이 접근 방식 자체가 성립하지 않으므로, **테스트를 새 공개 API를 사용하도록
다시 작성해야 한다.** 이는 이번 전환에서 가장 범위가 넓고 위험도가 높은 부분이다.

전환 방향:
- `AssemblyCarTest`/`Constraint1Test`/`Constraint2Test`의 `SetUp()`에 있는
  `memset(stack, 0, sizeof(stack));`는 삭제한다. `CarConfig`/`Car`가 지역 변수(테스트
  픽스처의 멤버)가 되므로 테스트마다 자동으로 깨끗한 상태로 시작한다 — 오히려
  전역 공유 상태에 의존하던 기존 구조보다 테스트 격리가 개선된다.
- `stack[CarType_Q] = X;` 형태의 대입은 `car.selectCarType(X);` 또는
  (판정 로직만 검증하고 싶다면) `CarConfig`를 세터로 직접 채우는 헬퍼 형태로 바꾼다.
- `EXPECT_EQ(stack[CarType_Q], SEDAN);` 같은 상태 확인은 `Car`/`CarConfig`에 필요한
  getter(`carType()` 등)를 노출해 대체한다.
- `isValidCheck()`/`testProducedCar()`를 직접 호출하던 테스트는 `car.isValid()`,
  `car.test()`로 바꾼다.
- 이 치환은 3단계처럼 단순 문자열 치환 몇 개로 끝나지 않고, **테스트 설계 자체(픽스처가
  전역을 초기화하는 방식 → 각 테스트가 자기 `Car` 인스턴스를 갖는 방식)를 바꾸는 작업**이다.
  따라서 별도의 전용 단계(아래 "2단계")로 분리하고, 한 커밋 안에서 테스트 전체를
  한 번에 옮긴다 (부분적으로 옮기면 신·구 접근 방식이 같은 파일에 섞여 더 헷갈린다).

## 단계별 계획

### 1단계 — `CompatibilityRule`/`RuleBook` 도입 (동작 변경 없음, 테스트 변경 없음)
- `checkViolation()` 내부 구현만 `RuleBook::checkViolation()` 호출로 바꾸고,
  `isValidCheck()`/`testProducedCar()`의 시그니처와 전역 `stack[]` 접근 방식은
  그대로 둔다 — `checkViolation(stack[...])`가 아니라 당장은 전역 `stack[]` 값을
  읽어 임시 `CarConfig`를 만들어 넘기는 어댑터로 시작해도 된다.
- 검증: 기존 `assemblyCar_Test.cpp` 전체가 수정 없이 그대로 PASS해야 한다
  (외부에서 관찰 가능한 함수 시그니처와 전역 상태 접근 방식을 하나도 바꾸지 않았으므로).
- 이 단계가 끝나면 규칙 하나짜리 클래스 5개 + 순회 로직만으로도 "규칙 추가 시
  한 곳만 수정" 목표는 이미 달성된다.

### 2단계 — `CarConfig`/`Car` 클래스 도입 + 테스트 전체 재작성
- 전역 `stack[10]`(및 아직 반영되지 않은 `docs/step3.md`의 `g_carConfig` 안)을
  완전히 제거하고, `Car`가 `CarConfig`를 멤버로 소유하도록 바꾼다.
- `select*` 4개 자유 함수, `isValidCheck()`, `runProducedCar()`, `testProducedCar()`를
  `Car`의 멤버 함수로 옮긴다. `assmblyCar.h`의 자유 함수 선언은 이 단계에서 제거된다.
- `assemblyCar_Test.cpp`를 위 "테스트 영향과 대응 방침"대로 전체 재작성한다 — 테스트
  이름과 각 테스트가 검증하는 조건(입력 조합 → PASS/FAIL, 사유 문자열)은 그대로 두고,
  접근 방식만 `stack[]` → `Car` 공개 API로 바꾼다.
- 검증: 재작성된 테스트가 기존과 동일한 이름·동일한 케이스로 전부 PASS해야 한다.
  테스트 diff를 "이름/케이스 변경 없음, 접근 방식만 변경"으로 리뷰할 수 있어야 한다.
- 이 단계가 이번 전환에서 가장 크고 위험한 단계다. 1단계와 분리해 독립 커밋으로 둔다.

### 3단계 — `ConsoleView`/`InputReader` 클래스로 재배치
- 4단계(`main()` 분해)에서 만든 `printStepPrompt`, `readAnswer`, `isAnswerInRange`,
  `STEP_RANGES`를 각각 `ConsoleView`, `InputReader` 클래스의 멤버로 옮긴다. 로직은
  그대로 이동만 한다.
- 이 함수들은 Release 전용 `static` 함수라 테스트 대상이 아니므로, 이 단계는 테스트
  파일에 영향이 없다.
- 검증: Release 빌드로 컴파일 확인 + 기존 수동 시나리오(정상 진행, 범위 밖 입력,
  숫자 아닌 입력, 뒤로가기/재시작, exit)로 출력이 동일한지 재확인.

### 4단계 — `AssemblyWizard`로 `main()` 루프 이관
- `main()`의 while 루프 본문(화면 출력 호출, 입력 읽기, 범위 검증, 뒤로가기/재시작,
  상태 전이 및 실행 디스패치)을 `AssemblyWizard::run()`으로 그대로 옮긴다.
- `main()`은 `AssemblyWizard` 인스턴스를 만들어 `run()`을 호출하는 두 줄짜리
  진입점으로 축소된다.
- Debug 분기의 `main()`(`RUN_ALL_TESTS()`)은 건드리지 않는다 — 이 클래스들은
  `#ifdef _DEBUG`/`#else` 밖 공용 영역에 선언해 두 분기 모두에서 보이게 한다.
- 검증: Release 빌드로 3단계와 동일한 수동 시나리오 재확인. Debug 빌드는 컴파일만
  확인(테스트 스위트 자체는 이 단계로 영향받지 않는다).

### 5단계 (선택) — 파일 분리
- 클래스가 늘어난 만큼 `assmblyCar.h`/`.cpp` 한 쌍에 전부 넣기보다 `CarConfig.h`,
  `CompatibilityRule.h`, `Car.h/.cpp`, `ConsoleView.h/.cpp`, `InputReader.h/.cpp`,
  `AssemblyWizard.h/.cpp`로 나누는 것을 검토한다.
- 새 파일을 추가하면 `Project1.vcxproj`에도 항목을 추가해야 컴파일에 포함된다 —
  MSBuild 프로젝트이므로 파일 추가만으로는 빌드에 포함되지 않는다는 점에 주의.
- 우선순위는 낮다. 1~4단계가 끝나 클래스 설계가 안정된 뒤 필요성을 재평가한다.

## 진행 순서와 커밋 단위

1단계는 동작·테스트 변경이 전혀 없어 위험이 가장 낮으므로 먼저 진행한다. 2단계는
테스트 재작성을 포함해 이번 전환에서 가장 넓고 위험한 범위이므로 반드시 별도 커밋으로
분리하고, 리뷰 시 "테스트 이름/케이스 불변, 접근 방식만 변경"인지를 diff로 확인한다.
3·4단계는 Release 전용 코드 재배치라 테스트에 영향이 없어 상대적으로 안전하다.
5단계는 선택 사항으로 별도 논의 후 착수한다.

## 리스크 및 주의사항

- **Debug/Release 분기 유지**: 지금까지의 모든 단계와 마찬가지로, 새 클래스들은
  `#ifdef _DEBUG`/`#else` 바깥 공용 영역에 두어야 Debug 빌드(테스트)에서도 보인다.
  `AssemblyWizard`만 Release 전용으로 남겨도 되지만, `Car`/`CarConfig`/`RuleBook`은
  테스트 대상이므로 반드시 공용 영역에 있어야 한다.
- **관찰 가능한 동작 불변**: 화면 출력 문구, 에러 메시지, PASS/FAIL 문구, 그리고
  여러 규칙이 동시에 위반될 때 어느 사유 문자열이 먼저 나오는지(규칙 순서)는 이번
  전환에서 절대 바뀌면 안 된다.
- **2단계가 유일하게 테스트 파일을 다시 쓰는 단계**: 1·3·4단계는 테스트에 영향이
  없도록 설계했다. 만약 2단계의 위험이 부담스럽다면, 2단계만 별도로 미루고 1·3·4단계만
  먼저 적용하는 것도 가능한 절충안이다 — 다만 그 경우 전역 `stack[]`이 남아있어
  "완전한" 객체지향 전환이라 보기는 어렵다.
- **`docs/step3.md`와의 관계**: 이 문서의 1~2단계가 `docs/step3.md`의 목표(전역 배열
  제거)를 상위 호환한다. `docs/step3.md`를 별도로 먼저 실행할 필요는 없다 — 오히려
  먼저 실행하면 "public 필드 구조체"를 거쳤다가 다시 "private 필드 클래스"로 한 번 더
  바꾸는 이중 작업이 된다.
- **가상 함수/동적 할당 도입에 대한 합의**: `CompatibilityRule`은 다형성을 위해
  가상 함수와 `std::unique_ptr` 기반 컨테이너를 사용한다. 이 프로젝트가 임베디드성
  제약(동적 할당 회피 등)이 없는 일반 Windows 콘솔 앱이므로 문제는 없지만, 규칙 5개
  정도의 소규모 목록에 전략 패턴이 과설계라고 판단되면 "함수 포인터 배열 +
  사유 문자열 테이블" 같은 더 가벼운 대안도 검토 가능하다. 이 문서는 전략 패턴을
  기본안으로 제시하되, 실제 착수 전 팀 판단에 따라 대안으로 바꿀 수 있다.

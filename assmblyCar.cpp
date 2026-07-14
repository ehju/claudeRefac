#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <memory>
#include <vector>

#include "assmblyCar.h"

#define CLEAR_SCREEN "\033[H\033[2J"

int stack[10];

void delay(int ms)
{
    volatile int sum = 0;
    for (int i = 0; i < 1000; i++)
    {
        for (int j = 0; j < 1000; j++)
        {
            for (int t = 0; t < ms; t++)
            {
                sum++;
            }
        }
    }
}

void selectCarType(int answer)
{
    stack[CarType_Q] = answer;
    if (answer == SEDAN)
        printf("차량 타입으로 Sedan을 선택하셨습니다.\n");
    if (answer == SUV)
        printf("차량 타입으로 SUV을 선택하셨습니다.\n");
    if (answer == TRUCK)
        printf("차량 타입으로 Truck을 선택하셨습니다.\n");
}

void selectEngine(int answer)
{
    stack[Engine_Q] = answer;
    if (answer == GM)
        printf("GM 엔진을 선택하셨습니다.\n");
    if (answer == TOYOTA)
        printf("TOYOTA 엔진을 선택하셨습니다.\n");
    if (answer == WIA)
        printf("WIA 엔진을 선택하셨습니다.\n");
}

void selectbrakeSystem(int answer)
{
    stack[brakeSystem_Q] = answer;
    if (answer == MANDO)
        printf("MANDO 제동장치를 선택하셨습니다.\n");
    if (answer == CONTINENTAL)
        printf("CONTINENTAL 제동장치를 선택하셨습니다.\n");
    if (answer == BOSCH_B)
        printf("BOSCH 제동장치를 선택하셨습니다.\n");
}

void selectSteeringSystem(int answer)
{
    stack[SteeringSystem_Q] = answer;
    if (answer == BOSCH_S)
        printf("BOSCH 조향장치를 선택하셨습니다.\n");
    if (answer == MOBIS)
        printf("MOBIS 조향장치를 선택하셨습니다.\n");
}

// docs/oop.md 1단계: 제한조건 1·2(docs/spec.md)를 규칙 클래스(전략 패턴)로 분리한다.
// CarConfig는 부품 조합을 나타내는 값 객체이고, CompatibilityRule 각각은 규칙 하나를
// 표현하며, RuleBook은 등록된 규칙을 순서대로 검사해 첫 위반 사유를 돌려준다.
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

class CompatibilityRule
{
public:
    virtual ~CompatibilityRule() = default;
    // 위반이면 사유 문자열을, 통과면 nullptr을 반환한다.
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

class SuvToyotaRule : public CompatibilityRule
{
public:
    const char* check(const CarConfig& c) const override
    {
        if (c.carType() == SUV && c.engine() == TOYOTA)
            return "SUV에는 TOYOTA엔진 사용 불가";
        return nullptr;
    }
};

class TruckWiaRule : public CompatibilityRule
{
public:
    const char* check(const CarConfig& c) const override
    {
        if (c.carType() == TRUCK && c.engine() == WIA)
            return "Truck에는 WIA엔진 사용 불가";
        return nullptr;
    }
};

class TruckMandoRule : public CompatibilityRule
{
public:
    const char* check(const CarConfig& c) const override
    {
        if (c.carType() == TRUCK && c.brakeSystem() == MANDO)
            return "Truck에는 Mando제동장치 사용 불가";
        return nullptr;
    }
};

class BoschPairingRule : public CompatibilityRule
{
public:
    const char* check(const CarConfig& c) const override
    {
        if (c.brakeSystem() == BOSCH_B && c.steeringSystem() != BOSCH_S)
            return "Bosch제동장치에는 Bosch조향장치 이외 사용 불가";
        return nullptr;
    }
};

// 규칙 목록을 기존 checkViolation()의 if/else 순서와 동일하게 등록·순회한다.
// 순서가 바뀌면 여러 규칙이 동시에 위반될 때 반환되는 사유 문자열이 달라지므로
// 반드시 이 순서를 유지해야 한다.
class RuleBook
{
public:
    RuleBook()
    {
        m_rules.push_back(std::make_unique<SedanContinentalRule>());
        m_rules.push_back(std::make_unique<SuvToyotaRule>());
        m_rules.push_back(std::make_unique<TruckWiaRule>());
        m_rules.push_back(std::make_unique<TruckMandoRule>());
        m_rules.push_back(std::make_unique<BoschPairingRule>());
    }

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

// 제한조건 1·2(docs/spec.md)를 판정하는 단일 지점.
// 위반한 규칙이 있으면 그 사유 문자열을, 없으면 nullptr을 반환한다.
// isValidCheck()와 testProducedCar()가 이 함수 하나만 참조하므로
// 두 함수의 판정 결과가 어긋날 수 없다.
// 전역 stack[]은 그대로 두고, RuleBook에 넘길 CarConfig만 임시로 채워 어댑터 역할을 한다
// (docs/oop.md 1단계 — stack[]을 완전히 제거하는 것은 2단계 범위).
static const char* checkViolation()
{
    static const RuleBook ruleBook;

    CarConfig config;
    config.setCarType(stack[CarType_Q]);
    config.setEngine(stack[Engine_Q]);
    config.setBrakeSystem(stack[brakeSystem_Q]);
    config.setSteeringSystem(stack[SteeringSystem_Q]);

    return ruleBook.checkViolation(config);
}

int isValidCheck()
{
    return checkViolation() == nullptr;
}

void runProducedCar()
{
    if (isValidCheck() == false)
    {
        printf("자동차가 동작되지 않습니다\n");
    }
    else
    {
        if (stack[Engine_Q] == BROKEN_ENGINE)
        {
            printf("엔진이 고장나있습니다.\n");
            printf("자동차가 움직이지 않습니다.\n");
        }
        else
        {
            if (stack[CarType_Q] == SEDAN)
                printf("Car Type : Sedan\n");
            if (stack[CarType_Q] == SUV)
                printf("Car Type : SUV\n");
            if (stack[CarType_Q] == TRUCK)
                printf("Car Type : Truck\n");
            if (stack[Engine_Q] == GM)
                printf("Engine : GM\n");
            if (stack[Engine_Q] == TOYOTA)
                printf("Engine : TOYOTA\n");
            if (stack[Engine_Q] == WIA)
                printf("Engine : WIA\n");
            if (stack[brakeSystem_Q] == MANDO)
                printf("Brake System : Mando\n");
            if (stack[brakeSystem_Q] == CONTINENTAL)
                printf("Brake System : Continental\n");
            if (stack[brakeSystem_Q] == BOSCH_B)
                printf("Brake System : Bosch\n");
            if (stack[SteeringSystem_Q] == BOSCH_S)
                printf("SteeringSystem : Bosch\n");
            if (stack[SteeringSystem_Q] == MOBIS)
                printf("SteeringSystem : Mobis\n");

            printf("자동차가 동작됩니다.\n");
        }
    }
}

void testProducedCar()
{
    const char* reason = checkViolation();
    if (reason != nullptr)
    {
        printf("자동차 부품 조합 테스트 결과 : FAIL\n");
        printf("%s\n", reason);
    }
    else
    {
        printf("자동차 부품 조합 테스트 결과 : PASS\n");
    }
}

#ifdef _DEBUG

#include "gmock/gmock.h"

int main()
{
    testing::InitGoogleMock();
    return RUN_ALL_TESTS();
}

#else

// Run_Test 단계에서 쓰이는 선택지("0. 처음 화면으로 돌아가기", "1. RUN", "2. Test")와
// 그 외 단계의 "0. 뒤로가기" 선택지에 공통으로 쓰이는 이름 있는 값.
enum RunTestAction
{
    GO_BACK = 0,
    RUN_CAR = 1,
    TEST_CAR = 2
};

static void printStepPrompt(int step)
{
    if (step == CarType_Q)
    {
        printf(CLEAR_SCREEN);

        printf("        ______________\n");
        printf("       /|            | \n");
        printf("  ____/_|_____________|____\n");
        printf(" |                      O  |\n");
        printf(" '-(@)----------------(@)--'\n");
        printf("===============================\n");
        printf("어떤 차량 타입을 선택할까요?\n");
        printf("1. Sedan\n");
        printf("2. SUV\n");
        printf("3. Truck\n");
    }
    else if (step == Engine_Q)
    {
        printf(CLEAR_SCREEN);
        printf("어떤 엔진을 탑재할까요?\n");
        printf("0. 뒤로가기\n");
        printf("1. GM\n");
        printf("2. TOYOTA\n");
        printf("3. WIA\n");
        printf("4. 고장난 엔진\n");
    }
    else if (step == brakeSystem_Q)
    {
        printf(CLEAR_SCREEN);
        printf("어떤 제동장치를 선택할까요?\n");
        printf("0. 뒤로가기\n");
        printf("1. MANDO\n");
        printf("2. CONTINENTAL\n");
        printf("3. BOSCH\n");
    }
    else if (step == SteeringSystem_Q)
    {
        printf(CLEAR_SCREEN);
        printf("어떤 조향장치를 선택할까요?\n");
        printf("0. 뒤로가기\n");
        printf("1. BOSCH\n");
        printf("2. MOBIS\n");
    }
    else if (step == Run_Test)
    {
        printf(CLEAR_SCREEN);
        printf("멋진 차량이 완성되었습니다.\n");
        printf("어떤 동작을 할까요?\n");
        printf("0. 처음 화면으로 돌아가기\n");
        printf("1. RUN\n");
        printf("2. Test\n");
    }
}

enum class InputResult
{
    Exit,
    NotANumber,
    Ok
};

// stdin에서 한 줄을 읽어 숫자로 파싱한다. 출력은 하지 않는 순수 파싱 함수이며,
// 결과에 따른 메시지 출력은 호출자(main)가 담당한다.
static InputResult readAnswer(char* buf, size_t bufSize, int* answerOut)
{
    fgets(buf, (int)bufSize, stdin);

    // 엔터 개행문자 제거
    char* context = nullptr;
    strtok_s(buf, "\r", &context);
    strtok_s(buf, "\n", &context);

    if (!strcmp(buf, "exit"))
    {
        return InputResult::Exit;
    }

    // 숫자로 된 대답인지 확인
    char* checkNumber;
    int answer = strtol(buf, &checkNumber, 10); // 문자열을 10진수로 변환

    // 입력받은 문자가 숫자가 아니라면
    if (*checkNumber != '\0')
    {
        return InputResult::NotANumber;
    }

    *answerOut = answer;
    return InputResult::Ok;
}

struct StepRange
{
    int step;
    int min;
    int max;
    const char* errorMessage;
};

static const StepRange STEP_RANGES[] = {
    { CarType_Q,        SEDAN,   TRUCK,         "ERROR :: 차량 타입은 1 ~ 3 범위만 선택 가능" },
    { Engine_Q,         GO_BACK, BROKEN_ENGINE, "ERROR :: 엔진은 1 ~ 4 범위만 선택 가능" },
    { brakeSystem_Q,    GO_BACK, BOSCH_B,       "ERROR :: 제동장치는 1 ~ 3 범위만 선택 가능" },
    { SteeringSystem_Q, GO_BACK, MOBIS,         "ERROR :: 조향장치는 1 ~ 2 범위만 선택 가능" },
    { Run_Test,         GO_BACK, TEST_CAR,      "ERROR :: Run 또는 Test 중 하나를 선택 필요" },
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
    return true;
}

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

        const char* rangeError = nullptr;
        if (!isAnswerInRange(step, answer, &rangeError))
        {
            printf("%s\n", rangeError);
            delay(800);
            continue;
        }

        // 처음으로 돌아가기
        if (answer == GO_BACK && step == Run_Test)
        {
            step = CarType_Q;
            continue;
        }

        // 이전으로 돌아가기
        if (answer == GO_BACK && step >= 1)
        {
            step -= 1;
            continue;
        }

        if (step == CarType_Q)
        {
            selectCarType(answer);
            delay(800);
            step = Engine_Q;
        }
        else if (step == Engine_Q)
        {
            selectEngine(answer);
            delay(800);
            step = brakeSystem_Q;
        }
        else if (step == brakeSystem_Q)
        {
            selectbrakeSystem(answer);
            delay(800);
            step = SteeringSystem_Q;
        }
        else if (step == SteeringSystem_Q)
        {
            selectSteeringSystem(answer);
            delay(800);
            step = Run_Test;
        }
        else if (step == Run_Test && answer == RUN_CAR)
        {
            runProducedCar();
            delay(2000);
        }
        else if (step == Run_Test && answer == TEST_CAR)
        {
            printf("Test...\n");
            delay(1500);
            testProducedCar();
            delay(2000);
        }
    }
}

#endif

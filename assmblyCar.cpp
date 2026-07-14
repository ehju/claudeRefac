#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "assmblyCar.h"

#define CLEAR_SCREEN "\033[H\033[2J"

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

void Car::selectCarType(int answer)
{
    m_config.setCarType(answer);
    if (answer == SEDAN)
        printf("차량 타입으로 Sedan을 선택하셨습니다.\n");
    if (answer == SUV)
        printf("차량 타입으로 SUV을 선택하셨습니다.\n");
    if (answer == TRUCK)
        printf("차량 타입으로 Truck을 선택하셨습니다.\n");
}

void Car::selectEngine(int answer)
{
    m_config.setEngine(answer);
    if (answer == GM)
        printf("GM 엔진을 선택하셨습니다.\n");
    if (answer == TOYOTA)
        printf("TOYOTA 엔진을 선택하셨습니다.\n");
    if (answer == WIA)
        printf("WIA 엔진을 선택하셨습니다.\n");
}

void Car::selectBrakeSystem(int answer)
{
    m_config.setBrakeSystem(answer);
    if (answer == MANDO)
        printf("MANDO 제동장치를 선택하셨습니다.\n");
    if (answer == CONTINENTAL)
        printf("CONTINENTAL 제동장치를 선택하셨습니다.\n");
    if (answer == BOSCH_B)
        printf("BOSCH 제동장치를 선택하셨습니다.\n");
}

void Car::selectSteeringSystem(int answer)
{
    m_config.setSteeringSystem(answer);
    if (answer == BOSCH_S)
        printf("BOSCH 조향장치를 선택하셨습니다.\n");
    if (answer == MOBIS)
        printf("MOBIS 조향장치를 선택하셨습니다.\n");
}

void Car::run() const
{
    if (isValid() == false)
    {
        printf("자동차가 동작되지 않습니다\n");
    }
    else
    {
        if (m_config.engine() == BROKEN_ENGINE)
        {
            printf("엔진이 고장나있습니다.\n");
            printf("자동차가 움직이지 않습니다.\n");
        }
        else
        {
            if (m_config.carType() == SEDAN)
                printf("Car Type : Sedan\n");
            if (m_config.carType() == SUV)
                printf("Car Type : SUV\n");
            if (m_config.carType() == TRUCK)
                printf("Car Type : Truck\n");
            if (m_config.engine() == GM)
                printf("Engine : GM\n");
            if (m_config.engine() == TOYOTA)
                printf("Engine : TOYOTA\n");
            if (m_config.engine() == WIA)
                printf("Engine : WIA\n");
            if (m_config.brakeSystem() == MANDO)
                printf("Brake System : Mando\n");
            if (m_config.brakeSystem() == CONTINENTAL)
                printf("Brake System : Continental\n");
            if (m_config.brakeSystem() == BOSCH_B)
                printf("Brake System : Bosch\n");
            if (m_config.steeringSystem() == BOSCH_S)
                printf("SteeringSystem : Bosch\n");
            if (m_config.steeringSystem() == MOBIS)
                printf("SteeringSystem : Mobis\n");

            printf("자동차가 동작됩니다.\n");
        }
    }
}

void Car::test() const
{
    const char* reason = m_ruleBook.checkViolation(m_config);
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

// docs/oop.md 3단계: 화면 출력 전담. 상태가 없으므로 어떤 단계든 그대로 재사용 가능하다.
class ConsoleView
{
public:
    void printStepPrompt(int step) const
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
};

// docs/oop.md 3단계: 입력 읽기/파싱/범위 검증 전담.
class InputReader
{
public:
    enum class Result
    {
        Exit,
        NotANumber,
        Ok
    };

    // stdin에서 한 줄을 읽어 숫자로 파싱한다. 출력은 하지 않는 순수 파싱 함수이며,
    // 결과에 따른 메시지 출력은 호출자(AssemblyWizard)가 담당한다.
    Result readAnswer(char* buf, size_t bufSize, int* answerOut) const
    {
        fgets(buf, (int)bufSize, stdin);

        // 엔터 개행문자 제거
        char* context = nullptr;
        strtok_s(buf, "\r", &context);
        strtok_s(buf, "\n", &context);

        if (!strcmp(buf, "exit"))
        {
            return Result::Exit;
        }

        // 숫자로 된 대답인지 확인
        char* checkNumber;
        int answer = strtol(buf, &checkNumber, 10); // 문자열을 10진수로 변환

        // 입력받은 문자가 숫자가 아니라면
        if (*checkNumber != '\0')
        {
            return Result::NotANumber;
        }

        *answerOut = answer;
        return Result::Ok;
    }

    bool isAnswerInRange(int step, int answer, const char** errorMessageOut) const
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
};

// docs/oop.md 4단계: 화면 출력/입력 읽기/범위 검증/뒤로가기·재시작/상태 전이를
// 담당하는 상태 머신. main()의 while(1) 루프를 대체한다.
class AssemblyWizard
{
public:
    int run()
    {
        char buf[100];

        while (1)
        {
            m_view.printStepPrompt(m_step);
            printf("===============================\n");

            printf("INPUT > ");
            int answer = 0;
            InputReader::Result result = m_input.readAnswer(buf, sizeof(buf), &answer);

            if (result == InputReader::Result::Exit)
            {
                printf("바이바이\n");
                break;
            }

            if (result == InputReader::Result::NotANumber)
            {
                printf("ERROR :: 숫자만 입력 가능\n");
                delay(800);
                continue;
            }

            const char* rangeError = nullptr;
            if (!m_input.isAnswerInRange(m_step, answer, &rangeError))
            {
                printf("%s\n", rangeError);
                delay(800);
                continue;
            }

            // 처음으로 돌아가기
            if (answer == GO_BACK && m_step == Run_Test)
            {
                m_step = CarType_Q;
                continue;
            }

            // 이전으로 돌아가기
            if (answer == GO_BACK && m_step >= 1)
            {
                m_step -= 1;
                continue;
            }

            if (m_step == CarType_Q)
            {
                m_car.selectCarType(answer);
                delay(800);
                m_step = Engine_Q;
            }
            else if (m_step == Engine_Q)
            {
                m_car.selectEngine(answer);
                delay(800);
                m_step = brakeSystem_Q;
            }
            else if (m_step == brakeSystem_Q)
            {
                m_car.selectBrakeSystem(answer);
                delay(800);
                m_step = SteeringSystem_Q;
            }
            else if (m_step == SteeringSystem_Q)
            {
                m_car.selectSteeringSystem(answer);
                delay(800);
                m_step = Run_Test;
            }
            else if (m_step == Run_Test && answer == RUN_CAR)
            {
                m_car.run();
                delay(2000);
            }
            else if (m_step == Run_Test && answer == TEST_CAR)
            {
                printf("Test...\n");
                delay(1500);
                m_car.test();
                delay(2000);
            }
        }

        return 0;
    }

private:
    Car m_car;
    ConsoleView m_view;
    InputReader m_input;
    int m_step = CarType_Q;
};

int main()
{
    AssemblyWizard wizard;
    return wizard.run();
}

#endif

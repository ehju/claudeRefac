#include <stdio.h>

#include "AssemblyWizard.h"

static void delay(int ms)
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

int AssemblyWizard::run()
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

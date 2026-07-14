#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "InputReader.h"
#include "Enums.h"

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

InputReader::Result InputReader::readAnswer(char* buf, size_t bufSize, int* answerOut) const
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

bool InputReader::isAnswerInRange(int step, int answer, const char** errorMessageOut) const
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

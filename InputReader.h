#pragma once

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
    Result readAnswer(char* buf, size_t bufSize, int* answerOut) const;

    bool isAnswerInRange(int step, int answer, const char** errorMessageOut) const;
};

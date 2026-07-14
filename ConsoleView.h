#pragma once

// docs/oop.md 3단계: 화면 출력 전담. 상태가 없으므로 어떤 단계든 그대로 재사용 가능하다.
class ConsoleView
{
public:
    void printStepPrompt(int step) const;
};

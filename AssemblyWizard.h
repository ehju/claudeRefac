#pragma once

#include "Enums.h"
#include "Car.h"
#include "ConsoleView.h"
#include "InputReader.h"

// docs/oop.md 4단계: 화면 출력/입력 읽기/범위 검증/뒤로가기·재시작/상태 전이를
// 담당하는 상태 머신. main()의 while(1) 루프를 대체한다.
class AssemblyWizard
{
public:
    int run();

private:
    Car m_car;
    ConsoleView m_view;
    InputReader m_input;
    int m_step = CarType_Q;
};

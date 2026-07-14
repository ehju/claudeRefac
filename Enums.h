#pragma once

// 현재 어느 질문 단계인지를 나타낸다.
enum QuestionType
{
    CarType_Q,
    Engine_Q,
    brakeSystem_Q,
    SteeringSystem_Q,
    Run_Test,
};

enum CarType
{
    SEDAN = 1,
    SUV,
    TRUCK
};

enum Engine
{
    GM = 1,
    TOYOTA,
    WIA,
    BROKEN_ENGINE
};

enum brakeSystem
{
    MANDO = 1,
    CONTINENTAL,
    BOSCH_B
};

enum SteeringSystem
{
    BOSCH_S = 1,
    MOBIS
};

// Run_Test 단계에서 쓰이는 선택지("0. 처음 화면으로 돌아가기", "1. RUN", "2. Test")와
// 그 외 단계의 "0. 뒤로가기" 선택지에 공통으로 쓰이는 이름 있는 값.
enum RunTestAction
{
    GO_BACK = 0,
    RUN_CAR = 1,
    TEST_CAR = 2
};

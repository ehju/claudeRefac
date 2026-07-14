#include <stdio.h>

#include "Car.h"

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

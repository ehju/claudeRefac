#pragma once

#include "CarConfig.h"
#include "CompatibilityRule.h"

// docs/oop.md 2단계: 조립 상태(CarConfig)와 판정(RuleBook)을 캡슐화한 조립 차량.
// 전역 stack[10] + select*/isValidCheck/runProducedCar/testProducedCar 자유 함수를 대체한다.
class Car
{
public:
    void selectCarType(int answer);
    void selectEngine(int answer);
    void selectBrakeSystem(int answer);
    void selectSteeringSystem(int answer);

    int carType() const         { return m_config.carType(); }
    int engine() const          { return m_config.engine(); }
    int brakeSystem() const     { return m_config.brakeSystem(); }
    int steeringSystem() const  { return m_config.steeringSystem(); }

    bool isValid() const { return m_ruleBook.checkViolation(m_config) == nullptr; }
    void run() const;
    void test() const;

private:
    CarConfig m_config;
    RuleBook m_ruleBook;
};

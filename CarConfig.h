#pragma once

// docs/oop.md 2단계: 부품 조합을 나타내는 값 객체. 전역 stack[10]을 대체한다.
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

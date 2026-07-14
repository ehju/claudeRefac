#pragma once

#include <memory>
#include <vector>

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

// 제약조건 1개를 표현하는 전략 패턴 인터페이스.
class CompatibilityRule
{
public:
    virtual ~CompatibilityRule() = default;
    // 위반이면 사유 문자열을, 통과면 nullptr을 반환한다.
    virtual const char* check(const CarConfig& config) const = 0;
};

class SedanContinentalRule : public CompatibilityRule
{
public:
    const char* check(const CarConfig& c) const override
    {
        if (c.carType() == SEDAN && c.brakeSystem() == CONTINENTAL)
            return "Sedan에는 Continental제동장치 사용 불가";
        return nullptr;
    }
};

class SuvToyotaRule : public CompatibilityRule
{
public:
    const char* check(const CarConfig& c) const override
    {
        if (c.carType() == SUV && c.engine() == TOYOTA)
            return "SUV에는 TOYOTA엔진 사용 불가";
        return nullptr;
    }
};

class TruckWiaRule : public CompatibilityRule
{
public:
    const char* check(const CarConfig& c) const override
    {
        if (c.carType() == TRUCK && c.engine() == WIA)
            return "Truck에는 WIA엔진 사용 불가";
        return nullptr;
    }
};

class TruckMandoRule : public CompatibilityRule
{
public:
    const char* check(const CarConfig& c) const override
    {
        if (c.carType() == TRUCK && c.brakeSystem() == MANDO)
            return "Truck에는 Mando제동장치 사용 불가";
        return nullptr;
    }
};

class BoschPairingRule : public CompatibilityRule
{
public:
    const char* check(const CarConfig& c) const override
    {
        if (c.brakeSystem() == BOSCH_B && c.steeringSystem() != BOSCH_S)
            return "Bosch제동장치에는 Bosch조향장치 이외 사용 불가";
        return nullptr;
    }
};

// 규칙 목록을 등록 순서대로 순회해 첫 위반 사유를 돌려준다.
// 순서가 바뀌면 여러 규칙이 동시에 위반될 때 반환되는 사유 문자열이 달라지므로
// 반드시 이 순서를 유지해야 한다.
class RuleBook
{
public:
    RuleBook()
    {
        m_rules.push_back(std::make_unique<SedanContinentalRule>());
        m_rules.push_back(std::make_unique<SuvToyotaRule>());
        m_rules.push_back(std::make_unique<TruckWiaRule>());
        m_rules.push_back(std::make_unique<TruckMandoRule>());
        m_rules.push_back(std::make_unique<BoschPairingRule>());
    }

    const char* checkViolation(const CarConfig& config) const
    {
        for (const auto& rule : m_rules)
        {
            if (const char* reason = rule->check(config))
                return reason;
        }
        return nullptr;
    }

private:
    std::vector<std::unique_ptr<CompatibilityRule>> m_rules;
};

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

void delay(int ms);

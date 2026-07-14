#pragma once

#include <memory>
#include <vector>

#include "Enums.h"
#include "CarConfig.h"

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

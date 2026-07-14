#ifdef _DEBUG

#include "gmock/gmock.h"
#include "assmblyCar.h"

class AssemblyCarTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        memset(stack, 0, sizeof(stack));
    }
};

TEST_F(AssemblyCarTest, SelectCarType_StoresAnswerInStack)
{
    selectCarType(SEDAN);
    EXPECT_EQ(stack[CarType_Q], SEDAN);
}

TEST_F(AssemblyCarTest, SelectEngine_StoresAnswerInStack)
{
    selectEngine(TOYOTA);
    EXPECT_EQ(stack[Engine_Q], TOYOTA);
}

TEST_F(AssemblyCarTest, SelectBrakeSystem_StoresAnswerInStack)
{
    selectbrakeSystem(MANDO);
    EXPECT_EQ(stack[brakeSystem_Q], MANDO);
}

TEST_F(AssemblyCarTest, SelectSteeringSystem_StoresAnswerInStack)
{
    selectSteeringSystem(BOSCH_S);
    EXPECT_EQ(stack[SteeringSystem_Q], BOSCH_S);
}

TEST_F(AssemblyCarTest, IsValidCheck_ValidCombination_ReturnsTrue)
{
    stack[CarType_Q] = SEDAN;
    stack[Engine_Q] = GM;
    stack[brakeSystem_Q] = MANDO;
    stack[SteeringSystem_Q] = BOSCH_S;

    EXPECT_TRUE(isValidCheck());
}

TEST_F(AssemblyCarTest, IsValidCheck_SedanWithContinentalBrake_ReturnsFalse)
{
    stack[CarType_Q] = SEDAN;
    stack[brakeSystem_Q] = CONTINENTAL;

    EXPECT_FALSE(isValidCheck());
}

TEST_F(AssemblyCarTest, IsValidCheck_SuvWithToyotaEngine_ReturnsFalse)
{
    stack[CarType_Q] = SUV;
    stack[Engine_Q] = TOYOTA;

    EXPECT_FALSE(isValidCheck());
}

TEST_F(AssemblyCarTest, IsValidCheck_TruckWithWiaEngine_ReturnsFalse)
{
    stack[CarType_Q] = TRUCK;
    stack[Engine_Q] = WIA;

    EXPECT_FALSE(isValidCheck());
}

TEST_F(AssemblyCarTest, IsValidCheck_TruckWithMandoBrake_ReturnsFalse)
{
    stack[CarType_Q] = TRUCK;
    stack[brakeSystem_Q] = MANDO;

    EXPECT_FALSE(isValidCheck());
}

TEST_F(AssemblyCarTest, IsValidCheck_BoschBrakeWithNonBoschSteering_ReturnsFalse)
{
    stack[brakeSystem_Q] = BOSCH_B;
    stack[SteeringSystem_Q] = MOBIS;

    EXPECT_FALSE(isValidCheck());
}

TEST_F(AssemblyCarTest, IsValidCheck_BoschBrakeWithBoschSteering_ReturnsTrue)
{
    stack[CarType_Q] = SUV;
    stack[Engine_Q] = GM;
    stack[brakeSystem_Q] = BOSCH_B;
    stack[SteeringSystem_Q] = BOSCH_S;

    EXPECT_TRUE(isValidCheck());
}

TEST_F(AssemblyCarTest, TestProducedCar_InvalidCombination_PrintsFail)
{
    stack[CarType_Q] = SEDAN;
    stack[brakeSystem_Q] = CONTINENTAL;

    testing::internal::CaptureStdout();
    testProducedCar();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
}

TEST_F(AssemblyCarTest, TestProducedCar_ValidCombination_PrintsPass)
{
    stack[CarType_Q] = SEDAN;
    stack[Engine_Q] = GM;
    stack[brakeSystem_Q] = MANDO;
    stack[SteeringSystem_Q] = BOSCH_S;

    testing::internal::CaptureStdout();
    testProducedCar();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("PASS"));
}

// docs/spec.md 제한조건 1:
// 제동장치에 Bosch 제품을 사용했다면, 조향장치도 Bosch 제품을 사용해야 한다.
// 다른 제한조건(제한조건 2)의 영향을 받지 않도록 CarType=SUV, Engine=GM으로 고정한다.
class Constraint1Test : public ::testing::Test
{
protected:
    void SetUp() override
    {
        memset(stack, 0, sizeof(stack));
        stack[CarType_Q] = SUV;
        stack[Engine_Q] = GM;
    }
};

TEST_F(Constraint1Test, BoschBrakeWithBoschSteering_IsValid)
{
    stack[brakeSystem_Q] = BOSCH_B;
    stack[SteeringSystem_Q] = BOSCH_S;

    EXPECT_TRUE(isValidCheck());
}

TEST_F(Constraint1Test, BoschBrakeWithMobisSteering_IsInvalid)
{
    stack[brakeSystem_Q] = BOSCH_B;
    stack[SteeringSystem_Q] = MOBIS;

    EXPECT_FALSE(isValidCheck());
}

TEST_F(Constraint1Test, MandoBrakeWithMobisSteering_IsValid)
{
    stack[brakeSystem_Q] = MANDO;
    stack[SteeringSystem_Q] = MOBIS;

    EXPECT_TRUE(isValidCheck());
}

TEST_F(Constraint1Test, ContinentalBrakeWithMobisSteering_IsValid)
{
    stack[brakeSystem_Q] = CONTINENTAL;
    stack[SteeringSystem_Q] = MOBIS;

    EXPECT_TRUE(isValidCheck());
}

TEST_F(Constraint1Test, TestProducedCar_BoschBrakeWithMobisSteering_PrintsFailWithReason)
{
    stack[brakeSystem_Q] = BOSCH_B;
    stack[SteeringSystem_Q] = MOBIS;

    testing::internal::CaptureStdout();
    testProducedCar();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
    EXPECT_THAT(output, testing::HasSubstr("Bosch제동장치에는 Bosch조향장치 이외 사용 불가"));
}

TEST_F(Constraint1Test, TestProducedCar_BoschBrakeWithBoschSteering_PrintsPass)
{
    stack[brakeSystem_Q] = BOSCH_B;
    stack[SteeringSystem_Q] = BOSCH_S;

    testing::internal::CaptureStdout();
    testProducedCar();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("PASS"));
}

// docs/spec.md 제한조건 2:
// - Continental은 Sedan용 제동장치를 만들지 않는다. (Sedan + Continental 불가)
// - 도요타는 SUV용 엔진을 만들지 않는다. (SUV + Toyota 불가)
// - WIA는 Truck용 엔진을 만들지 않는다. (Truck + WIA 불가)
// - Mando는 Truck용 제동장치를 만들지 않는다. (Truck + Mando 불가)
// 제한조건 1(Bosch 브레이크-조향 규칙)의 영향을 피하기 위해 브레이크는 기본적으로
// Mando, 조향은 Bosch로 고정해두고 각 테스트에서 필요한 값만 덮어쓴다.
class Constraint2Test : public ::testing::Test
{
protected:
    void SetUp() override
    {
        memset(stack, 0, sizeof(stack));
        stack[Engine_Q] = GM;
        stack[brakeSystem_Q] = MANDO;
        stack[SteeringSystem_Q] = BOSCH_S;
    }
};

TEST_F(Constraint2Test, SedanWithContinentalBrake_IsInvalid)
{
    stack[CarType_Q] = SEDAN;
    stack[brakeSystem_Q] = CONTINENTAL;

    EXPECT_FALSE(isValidCheck());
}

TEST_F(Constraint2Test, ContinentalBrakeOnNonSedan_IsValid)
{
    stack[CarType_Q] = SUV;
    stack[brakeSystem_Q] = CONTINENTAL;

    EXPECT_TRUE(isValidCheck());
}

TEST_F(Constraint2Test, SuvWithToyotaEngine_IsInvalid)
{
    stack[CarType_Q] = SUV;
    stack[Engine_Q] = TOYOTA;

    EXPECT_FALSE(isValidCheck());
}

TEST_F(Constraint2Test, ToyotaEngineOnNonSuv_IsValid)
{
    stack[CarType_Q] = SEDAN;
    stack[Engine_Q] = TOYOTA;

    EXPECT_TRUE(isValidCheck());
}

TEST_F(Constraint2Test, TruckWithWiaEngine_IsInvalid)
{
    stack[CarType_Q] = TRUCK;
    stack[Engine_Q] = WIA;

    EXPECT_FALSE(isValidCheck());
}

TEST_F(Constraint2Test, WiaEngineOnNonTruck_IsValid)
{
    stack[CarType_Q] = SUV;
    stack[Engine_Q] = WIA;

    EXPECT_TRUE(isValidCheck());
}

TEST_F(Constraint2Test, TruckWithMandoBrake_IsInvalid)
{
    stack[CarType_Q] = TRUCK;
    stack[brakeSystem_Q] = MANDO;

    EXPECT_FALSE(isValidCheck());
}

TEST_F(Constraint2Test, MandoBrakeOnNonTruck_IsValid)
{
    stack[CarType_Q] = SUV;
    stack[brakeSystem_Q] = MANDO;

    EXPECT_TRUE(isValidCheck());
}

TEST_F(Constraint2Test, TestProducedCar_SedanWithContinentalBrake_PrintsFailWithReason)
{
    stack[CarType_Q] = SEDAN;
    stack[brakeSystem_Q] = CONTINENTAL;

    testing::internal::CaptureStdout();
    testProducedCar();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
    EXPECT_THAT(output, testing::HasSubstr("Sedan에는 Continental제동장치 사용 불가"));
}

TEST_F(Constraint2Test, TestProducedCar_SuvWithToyotaEngine_PrintsFailWithReason)
{
    stack[CarType_Q] = SUV;
    stack[Engine_Q] = TOYOTA;

    testing::internal::CaptureStdout();
    testProducedCar();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
    EXPECT_THAT(output, testing::HasSubstr("SUV에는 TOYOTA엔진 사용 불가"));
}

TEST_F(Constraint2Test, TestProducedCar_TruckWithWiaEngine_PrintsFailWithReason)
{
    stack[CarType_Q] = TRUCK;
    stack[Engine_Q] = WIA;

    testing::internal::CaptureStdout();
    testProducedCar();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
    EXPECT_THAT(output, testing::HasSubstr("Truck에는 WIA엔진 사용 불가"));
}

TEST_F(Constraint2Test, TestProducedCar_TruckWithMandoBrake_PrintsFailWithReason)
{
    stack[CarType_Q] = TRUCK;
    stack[brakeSystem_Q] = MANDO;

    testing::internal::CaptureStdout();
    testProducedCar();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
    EXPECT_THAT(output, testing::HasSubstr("Truck에는 Mando제동장치 사용 불가"));
}

#endif

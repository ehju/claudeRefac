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

#endif

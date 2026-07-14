#ifdef _DEBUG

#include "gmock/gmock.h"
#include "assmblyCar.h"

class AssemblyCarTest : public ::testing::Test
{
protected:
    Car car;
};

TEST_F(AssemblyCarTest, SelectCarType_StoresAnswerInStack)
{
    car.selectCarType(SEDAN);
    EXPECT_EQ(car.carType(), SEDAN);
}

TEST_F(AssemblyCarTest, SelectEngine_StoresAnswerInStack)
{
    car.selectEngine(TOYOTA);
    EXPECT_EQ(car.engine(), TOYOTA);
}

TEST_F(AssemblyCarTest, SelectBrakeSystem_StoresAnswerInStack)
{
    car.selectBrakeSystem(MANDO);
    EXPECT_EQ(car.brakeSystem(), MANDO);
}

TEST_F(AssemblyCarTest, SelectSteeringSystem_StoresAnswerInStack)
{
    car.selectSteeringSystem(BOSCH_S);
    EXPECT_EQ(car.steeringSystem(), BOSCH_S);
}

TEST_F(AssemblyCarTest, IsValidCheck_ValidCombination_ReturnsTrue)
{
    car.selectCarType(SEDAN);
    car.selectEngine(GM);
    car.selectBrakeSystem(MANDO);
    car.selectSteeringSystem(BOSCH_S);

    EXPECT_TRUE(car.isValid());
}

TEST_F(AssemblyCarTest, IsValidCheck_SedanWithContinentalBrake_ReturnsFalse)
{
    car.selectCarType(SEDAN);
    car.selectBrakeSystem(CONTINENTAL);

    EXPECT_FALSE(car.isValid());
}

TEST_F(AssemblyCarTest, IsValidCheck_SuvWithToyotaEngine_ReturnsFalse)
{
    car.selectCarType(SUV);
    car.selectEngine(TOYOTA);

    EXPECT_FALSE(car.isValid());
}

TEST_F(AssemblyCarTest, IsValidCheck_TruckWithWiaEngine_ReturnsFalse)
{
    car.selectCarType(TRUCK);
    car.selectEngine(WIA);

    EXPECT_FALSE(car.isValid());
}

TEST_F(AssemblyCarTest, IsValidCheck_TruckWithMandoBrake_ReturnsFalse)
{
    car.selectCarType(TRUCK);
    car.selectBrakeSystem(MANDO);

    EXPECT_FALSE(car.isValid());
}

TEST_F(AssemblyCarTest, IsValidCheck_BoschBrakeWithNonBoschSteering_ReturnsFalse)
{
    car.selectBrakeSystem(BOSCH_B);
    car.selectSteeringSystem(MOBIS);

    EXPECT_FALSE(car.isValid());
}

TEST_F(AssemblyCarTest, IsValidCheck_BoschBrakeWithBoschSteering_ReturnsTrue)
{
    car.selectCarType(SUV);
    car.selectEngine(GM);
    car.selectBrakeSystem(BOSCH_B);
    car.selectSteeringSystem(BOSCH_S);

    EXPECT_TRUE(car.isValid());
}

TEST_F(AssemblyCarTest, TestProducedCar_InvalidCombination_PrintsFail)
{
    car.selectCarType(SEDAN);
    car.selectBrakeSystem(CONTINENTAL);

    testing::internal::CaptureStdout();
    car.test();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
}

TEST_F(AssemblyCarTest, TestProducedCar_ValidCombination_PrintsPass)
{
    car.selectCarType(SEDAN);
    car.selectEngine(GM);
    car.selectBrakeSystem(MANDO);
    car.selectSteeringSystem(BOSCH_S);

    testing::internal::CaptureStdout();
    car.test();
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
        car.selectCarType(SUV);
        car.selectEngine(GM);
    }

    Car car;
};

TEST_F(Constraint1Test, BoschBrakeWithBoschSteering_IsValid)
{
    car.selectBrakeSystem(BOSCH_B);
    car.selectSteeringSystem(BOSCH_S);

    EXPECT_TRUE(car.isValid());
}

TEST_F(Constraint1Test, BoschBrakeWithMobisSteering_IsInvalid)
{
    car.selectBrakeSystem(BOSCH_B);
    car.selectSteeringSystem(MOBIS);

    EXPECT_FALSE(car.isValid());
}

TEST_F(Constraint1Test, MandoBrakeWithMobisSteering_IsValid)
{
    car.selectBrakeSystem(MANDO);
    car.selectSteeringSystem(MOBIS);

    EXPECT_TRUE(car.isValid());
}

TEST_F(Constraint1Test, ContinentalBrakeWithMobisSteering_IsValid)
{
    car.selectBrakeSystem(CONTINENTAL);
    car.selectSteeringSystem(MOBIS);

    EXPECT_TRUE(car.isValid());
}

TEST_F(Constraint1Test, TestProducedCar_BoschBrakeWithMobisSteering_PrintsFailWithReason)
{
    car.selectBrakeSystem(BOSCH_B);
    car.selectSteeringSystem(MOBIS);

    testing::internal::CaptureStdout();
    car.test();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
    EXPECT_THAT(output, testing::HasSubstr("Bosch제동장치에는 Bosch조향장치 이외 사용 불가"));
}

TEST_F(Constraint1Test, TestProducedCar_BoschBrakeWithBoschSteering_PrintsPass)
{
    car.selectBrakeSystem(BOSCH_B);
    car.selectSteeringSystem(BOSCH_S);

    testing::internal::CaptureStdout();
    car.test();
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
        car.selectEngine(GM);
        car.selectBrakeSystem(MANDO);
        car.selectSteeringSystem(BOSCH_S);
    }

    Car car;
};

TEST_F(Constraint2Test, SedanWithContinentalBrake_IsInvalid)
{
    car.selectCarType(SEDAN);
    car.selectBrakeSystem(CONTINENTAL);

    EXPECT_FALSE(car.isValid());
}

TEST_F(Constraint2Test, ContinentalBrakeOnNonSedan_IsValid)
{
    car.selectCarType(SUV);
    car.selectBrakeSystem(CONTINENTAL);

    EXPECT_TRUE(car.isValid());
}

TEST_F(Constraint2Test, SuvWithToyotaEngine_IsInvalid)
{
    car.selectCarType(SUV);
    car.selectEngine(TOYOTA);

    EXPECT_FALSE(car.isValid());
}

TEST_F(Constraint2Test, ToyotaEngineOnNonSuv_IsValid)
{
    car.selectCarType(SEDAN);
    car.selectEngine(TOYOTA);

    EXPECT_TRUE(car.isValid());
}

TEST_F(Constraint2Test, TruckWithWiaEngine_IsInvalid)
{
    car.selectCarType(TRUCK);
    car.selectEngine(WIA);

    EXPECT_FALSE(car.isValid());
}

TEST_F(Constraint2Test, WiaEngineOnNonTruck_IsValid)
{
    car.selectCarType(SUV);
    car.selectEngine(WIA);

    EXPECT_TRUE(car.isValid());
}

TEST_F(Constraint2Test, TruckWithMandoBrake_IsInvalid)
{
    car.selectCarType(TRUCK);
    car.selectBrakeSystem(MANDO);

    EXPECT_FALSE(car.isValid());
}

TEST_F(Constraint2Test, MandoBrakeOnNonTruck_IsValid)
{
    car.selectCarType(SUV);
    car.selectBrakeSystem(MANDO);

    EXPECT_TRUE(car.isValid());
}

TEST_F(Constraint2Test, TestProducedCar_SedanWithContinentalBrake_PrintsFailWithReason)
{
    car.selectCarType(SEDAN);
    car.selectBrakeSystem(CONTINENTAL);

    testing::internal::CaptureStdout();
    car.test();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
    EXPECT_THAT(output, testing::HasSubstr("Sedan에는 Continental제동장치 사용 불가"));
}

TEST_F(Constraint2Test, TestProducedCar_SuvWithToyotaEngine_PrintsFailWithReason)
{
    car.selectCarType(SUV);
    car.selectEngine(TOYOTA);

    testing::internal::CaptureStdout();
    car.test();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
    EXPECT_THAT(output, testing::HasSubstr("SUV에는 TOYOTA엔진 사용 불가"));
}

TEST_F(Constraint2Test, TestProducedCar_TruckWithWiaEngine_PrintsFailWithReason)
{
    car.selectCarType(TRUCK);
    car.selectEngine(WIA);

    testing::internal::CaptureStdout();
    car.test();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
    EXPECT_THAT(output, testing::HasSubstr("Truck에는 WIA엔진 사용 불가"));
}

TEST_F(Constraint2Test, TestProducedCar_TruckWithMandoBrake_PrintsFailWithReason)
{
    car.selectCarType(TRUCK);
    car.selectBrakeSystem(MANDO);

    testing::internal::CaptureStdout();
    car.test();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_THAT(output, testing::HasSubstr("FAIL"));
    EXPECT_THAT(output, testing::HasSubstr("Truck에는 Mando제동장치 사용 불가"));
}

#endif

#pragma once

// docs/oop.md 5단계: 클래스를 파일별로 분리했다. 이 헤더는 assemblyCar_Test.cpp가
// 기존처럼 #include "assmblyCar.h" 하나로 Car/CarConfig/enum에 접근할 수 있도록
// 남겨둔 얇은 파사드다.
#include "Enums.h"
#include "CarConfig.h"
#include "CompatibilityRule.h"
#include "Car.h"

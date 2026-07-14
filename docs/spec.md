# 요구사항 명세서

출처: `pdf/[CRA_AI] Day2_1_Agentic Engineering.pdf` 20~24페이지

## 1. 차량 제조 순서

차량은 다음 세 단계를 순서대로 거쳐 제조된다.

1. **자동차 타입을 선택한다.**
   - 세단(Sedan), SUV, 트럭(Truck)
2. **자동차에 들어갈 부품을 선택한다.**
   - 엔진, 제동장치, 조향장치
3. **완성된 차량을 테스트한다.**
   - 선택한 부품이 자동차 타입에 사용 가능한지 검사

## 2. 제조 순서 1) 자동차 타입 선택

- 차량의 종류를 선택한다.
- 총 세 가지 타입을 제작할 수 있으며(Sedan, SUV, Truck), 향후에 타입이 더 추가될 수 있다.

## 3. 제조 순서 2) 자동차 조립

엔진, 제동장치, 조향장치를 각각 선택한다.

| 부품 | 선택 가능한 제조사 |
| --- | --- |
| Engine | GM, TOYOTA, WIA |
| brake System | MANDO, Continental, Bosch |
| SteeringSystem | Bosch, Mobis |

## 4. 제조 순서 3) 자동차 완성 가능조합 확인

### 제한조건 1

- 제동장치에 Bosch 제품을 사용했다면, 조향장치도 Bosch 제품을 사용해야 한다. (타사 제품과 호환되지 않는다.)

### 제한조건 2

- Continental은 Sedan용 제동장치를 만들지 않는다. (→ 세단에 Continental 제품 사용 불가)
- 도요타는 SUV용 엔진을 만들지 않는다.
- WIA는 Truck용 엔진을 만들지 않는다.
- Mando는 Truck용 제동장치(brake System)을 만들지 않는다.

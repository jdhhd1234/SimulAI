# 에러및 구조설계 문법설계문제(2026/07/29)

- float, double, int만 하려고 해서 template을 class안에 넣었더니 제약이 너무 심함
```C++
template <typename T>
concept Numeric =
    std::same_as<std::remove_cvref_t<T>, int> ||
    std::same_as<std::remove_cvref_t<T>, float> ||
    std::same_as<std::remove_cvref_t<T>, double>;
template <Numeric T>
class UtilityMilitary
{
public:
    /*
    UtilityMilitary Update Role

        - 외부 SuperEvent에 따라서 값이 바뀌는걸 장기적으로 진행시켜주는 역할
        - 소유권
            -
    */
    void Update(
        T& value,
        T& minValue,
        T& maxValue,
        T& outNorm,
        T& outSigmoid);
};
```
 - namespace로 전환?'

### 큰흐름

- 1. SuperEvent발생
	 
- 2. std::vector에 올라간 지표가 바뀜
	
- 3. AI부가적 연산중 하나인 ExtraUtility가(High/Low)Best각각 끌어모아서 Sigmoid2개로 도출
	
- 4. GOAP or UtilityAI가 Low는 낮추는데 High는 올리는걸 목표로 삼음
	- 약간문제
		- Action 사용을 하면 세부지표가 바뀌고 그 다음 AI연산용 Sigmoid가 바뀌는데 GOAP혹은 UtilityAI가 세부지표를 알아야지 Action을 선택할수 있음
			- 약간의 해결법
				- min, max, sigmoid, norm값을 빼고 오직 Value만 읽도록 시킨다
	
- 5. Action을 AI가 사용및 발동
	
- 6. Action이 잘먹힐지 안될지는 Random난수 시스템이 결정
	
- 7. 1번 뺴고 계속 반복

- 부가설정
	- 아직까지는 전부 CLI로 출력및 계산
- 주요목표
	- 군사말고 경제만 일단 하도록 설정


#### 중간흐름

- 그전에 지금 데이터가 크기와 내용이 너무 커서 평탄화가 필요함
	- 어떻게 평탄화?
		- Python파서에서 UtilitySystem{이름}.hpp를 싹다 읽음
			- 출력이름: UtilityFinal.hpp
		- HighBest는 HighBest끼리 다 모아서 Sigmoid처리
		- LowBest는 LowBest끼리 다 모아서 Sigmoid처리
			- 값이 이론상 2개가 나와야함 
				- 이게 Utility AI가 분석해야할꺼
- UtilityAI 중간설계
	- 전재조건
		- 값 2개가 hpp에 저장되어있음
			- HighBest
			- LowBest
		- C++는 오직 Best의 값들을 가지고 연산만 수행
		- Action을 최소 한 국가당 10개 정도 임시로 만들기(UtilityAI가 사용할수 있게)
	- UtilityAI 소유권 설정
		- Core
			- 역할
				- 데이터 2개 가져오기
				- value에 따라서 값이 바뀌는걸 계속 연산
- 더큰 문제점
	- minmax하고 sigmoid하면 sigmoid가 감염됨 극단값에
- 해결법
	- Robust Scaler + Sigmoid를 사용


##### 갑자기 아이디어

Lua에서 코드를 

``` Lua
local demography_HighBest = {
	Normalize = RobustCpp(),
	Formula = LogCpp(),
	population = 341784857,
	population_min = 0,
	population_max = 1000000000,
	population_growth_rate = 0.58,
	population_growth_rate_min = -5.00,
	population_growth_rate_max = 10.00,
	population_density = 37.37,
	population_density_min = 0.00,
	population_density_max = 500.00
}
```

이렇게 작성하면(이 값은 초기 설정값) 파이썬 IR이 읽어서 hpp코드로 생성 그리고 C++은 데이터를 Lua로 부터 직할로 받아오는게 아니라 hpp바탕으로 읽음

hpp/cpp설계
- hpp에서는
	- enum class
	- inline constexpr
	- struct
- cpp는 절떄 안만듬
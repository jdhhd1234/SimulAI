# 어떻게 Lua를 작성하나요?

- AI 필요한 데이터
	- struct데이터(UtilitySystem으로 시작하는 hpp파일)
	- LuaModder Binding Data
	
- 지금 가능한 Root Data
	- USA
	- Magic

## 제공 API

- BernoulliLua(double percentage)
	- `BernoulliLua(80.0)` 80% 확률로 true
	- `BernoulliLua(54.0)` 54% 확률로 true
	- `BernoulliLua(32.0)` 32% 확률로 true

## 쓸수있는 변수 데이터

- varname_min = 최소값
- varname_max = 최대값
- varname_norm = 평균값(minmax정규화)
- varname_sigmoid = sigmoid를 최종적으로 한 값

## 알아야할 표기법

- HighBest = 높을수록 좋다
- LowBest =  낮을수록 좋다

## 데이터 접근법

- 국가이름.구조체값.변수
	- 예시
		- `print(USA.country.country_name)
	     `print(USA.government_sigmoid_result.executive_departments`

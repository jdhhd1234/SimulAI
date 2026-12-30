# 모드 작성법 (Lua)

모드 폴더의 `main.lua`가 시작점이다. Lua는 모델을 **정의만** 한다. 계산은 전부 C++ 엔진이 하고, 시뮬레이션 중에는 Lua가 실행되지 않는다.

```text
SimulAI build mods/base world.db    Lua를 읽고 검사해서 sqlite3 파일로 저장
SimulAI run world.db 24             24턴 실행. 결과는 history 테이블에 저장
SimulAI gui world.db                상태 탐색기
```

Lua를 고치면 `build`만 다시 하면 된다. C++ 재컴파일은 필요 없다. `build`는 기존 모델과 기록을 교체하고, `run`은 항상 0턴부터 다시 시작한다.

## 예제

```lua
Simulation { time_unit = "month", steps_per_turn = 4 }

Country "USA" {
    economy = {
        country_name = "UnitedStates",
        growth = 0.02,
        gdp = Stock { value = 1000, min = 0, max = 5000, best = "high" },
        gdp_growth = Flow { to = "gdp", rate = "gdp * growth" },
        gdp_double = Aux { expr = "gdp * 2" },
    },
}

Actions "USA" {
    TaxCut = { tax_rate_change = -2, duration_months = 12 },
}
```

`Include "usa/economy"`는 모드 폴더 안의 `usa/economy.lua`를 한 번 실행한다. 같은 변수를 다시 정의하면 나중 정의가 이긴다.

## 변수 종류

| 종류 | 뜻 | 필드 |
|---|---|---|
| `Const` | 고정값. 숫자만 써도 된다 | `value` |
| `Stock` | 쌓이는 양. Flow로만 변한다 | `value` |
| `Flow` | 1턴당 변화율. `from`에서 빠지고 `to`에 더해진다 | `rate`, `from`, `to` (둘 중 하나는 필수) |
| `Aux` | 매 스텝 다시 계산되는 값 | `expr` |

공통 선택 필드: `min`과 `max`(함께 써야 한다), `best = "high"` 또는 `"low"`. `min`, `max`는 정규화용 범위이며 값을 제한하지 않는다. Stock이 음수가 되면 안 되면 `rate`에서 막는다.

## 수식

- 연산: `+ - * / ^`, 비교 `< <= > >= == !=` (참 1, 거짓 0)
- 함수: `min(a,b)` `max(a,b)` `clamp(x,low,high)` `if(조건,a,b)` `abs` `sqrt` `exp` `log` `sigmoid`
- `time`: 현재 시간(턴)
- 이름은 같은 그룹의 `gdp`, 같은 국가의 `economy.gdp`, 전체 이름 `USA.economy.gdp` 순으로 찾는다.
- 되먹임 고리에는 Stock이 하나 이상 있어야 한다. Aux와 Flow끼리만 돌면 오류다.

`Actions`는 DB에 저장만 된다. 실행하는 기능은 아직 없다.

-- 미국 경제·인구 시스템 동역학 모델. 1턴 = 1개월, 비율(%)은 연율.
Country "USA" {
    demography = {
        population = Stock { value = 341784857, min = 0, max = 1000000000, best = "high" },
        population_growth_rate = Const { value = 0.58, min = -5.00, max = 10.00, best = "high" },

        net_growth = Flow { to = "population", rate = "population * population_growth_rate / 100 / 12" },
    },

    economy = {
        gdp_current = Stock { value = 29184000000000, min = 0, max = 100000000000000, best = "high" },
        gdp_real_growth = Aux { expr = "potential_growth + okun * (natural_unemployment - unemployment_rate)", min = -20.00, max = 20.00, best = "high" },
        gdp_per_capita = Aux { expr = "gdp_current / demography.population", min = 0, max = 200000, best = "high" },
        labor_force = Aux { expr = "employed + unemployed", min = 0, max = 500000000, best = "high" },
        labor_force_participation = Const { value = 62.60, min = 0.00, max = 100.00, best = "high" },
        employed = Stock { value = 163912000, min = 0, max = 500000000, best = "high" },
        median_household_income = Const { value = 80610, min = 0, max = 250000, best = "high" },
        federal_revenue = Aux { expr = "gdp_current * revenue_share", min = 0, max = 20000000000000, best = "high" },
        inflation_rate = Stock { value = 2.90, min = -10.00, max = 100.00, best = "low" },
        unemployment_rate = Aux { expr = "unemployed / labor_force * 100", min = 0.00, max = 100.00, best = "low" },
        unemployed = Stock { value = 6830000, min = 0, max = 50000000, best = "low" },
        poverty_rate = Const { value = 11.10, min = 0.00, max = 100.00, best = "low" },
        gini_index = Const { value = 41.80, min = 0.00, max = 100.00, best = "low" },
        federal_spending = Aux { expr = "gdp_current * spending_share", min = 0, max = 20000000000000, best = "low" },
        budget_balance = Aux { expr = "federal_revenue - federal_spending", min = -10000000000000, max = 5000000000000, best = "low" },
        public_debt = Stock { value = 35800000000000, min = 0, max = 100000000000000, best = "low" },
        household_debt = Const { value = 18000000000000, min = 0, max = 50000000000000, best = "low" },
        exports = Const { value = 3191000000000, min = 0, max = 10000000000000, best = "low" },
        imports = Const { value = 4110000000000, min = 0, max = 10000000000000, best = "low" },
        trade_balance = Aux { expr = "exports - imports", min = -5000000000000, max = 5000000000000, best = "low" },
        corporate_tax_rate = Const { value = 21.00, min = 0.00, max = 100.00, best = "low" },
        personal_tax_top_rate = Const { value = 37.00, min = 0.00, max = 100.00, best = "low" },
        policy_rate = Stock { value = 4.50, min = -5.00, max = 30.00, best = "low" },

        -- 모델 계수. 통계가 아니라 초기값이 평형에 가깝도록 잡은 가정값이다.
        potential_growth = 2.8,        -- %/년
        natural_unemployment = 4.0,    -- %
        okun = 1.0,                    -- 실업률 1%p 차이당 성장률 변화(%p)
        inflation_target = 2.0,        -- %
        inflation_anchoring = 0.05,    -- 매달 목표와의 격차 중 줄어드는 비율
        phillips = 0.05,               -- 실업률 1%p 차이당 월간 물가 변화(%p)
        neutral_real_rate = 1.6,       -- %
        rate_sensitivity = 0.05,       -- 실질금리 1%p 차이당 수요 변화
        job_finding_rate = 0.24,       -- 월
        separation_rate = 0.01,        -- 월
        revenue_share = 0.168586,      -- GDP 대비 연방 세입
        spending_share = 0.231291,     -- GDP 대비 연방 지출

        debt_to_gdp = Aux { expr = "public_debt / gdp_current * 100", min = 0, max = 300, best = "low" },
        demand = Aux { expr = "clamp(1 + rate_sensitivity * (neutral_real_rate - (policy_rate - inflation_rate)), 0.5, 1.5)" },
        policy_target = Aux { expr = "max(0, neutral_real_rate + inflation_rate + 0.5 * (inflation_rate - inflation_target) + 0.5 * (natural_unemployment - unemployment_rate))" },

        labor_entry = Flow { to = "unemployed", rate = "labor_force * demography.population_growth_rate / 100 / 12" },
        hires = Flow { from = "unemployed", to = "employed", rate = "unemployed * job_finding_rate * demand" },
        layoffs = Flow { from = "employed", to = "unemployed", rate = "employed * separation_rate / demand" },
        gdp_growth = Flow { to = "gdp_current", rate = "gdp_current * (gdp_real_growth + inflation_rate) / 100 / 12" },
        deficit = Flow { to = "public_debt", rate = "-budget_balance / 12" },
        inflation_change = Flow { to = "inflation_rate", rate = "inflation_anchoring * (inflation_target - inflation_rate) + phillips * (natural_unemployment - unemployment_rate)" },
        policy_change = Flow { to = "policy_rate", rate = "(policy_target - policy_rate) / 6" },
    },
}

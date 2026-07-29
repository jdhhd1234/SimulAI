-- Auto Generated Action Lua
-- Do Not Edit Manually

local Actions = {}

local function GetUSA(world, index_number)
    return GetRoot(world, index_number).uSA
end

local function Clamp(value, min_value, max_value)
    if value < min_value then
        return min_value
    end

    if value > max_value then
        return max_value
    end

    return value
end

local function RecomputeMetric(group, field_name)
    local min_name = field_name .. "_min"
    local max_name = field_name .. "_max"
    local norm_name = field_name .. "_norm"
    local sigmoid_name = field_name .. "_sigmoid"
    local min_value = group[min_name]
    local max_value = group[max_name]
    local current_value = group[field_name]

    if min_value == nil or max_value == nil or current_value == nil then
        return
    end

    current_value = Clamp(current_value, min_value, max_value)
    group[field_name] = current_value

    if max_value == min_value then
        group[norm_name] = 0.0
    else
        group[norm_name] = (current_value - min_value) / (max_value - min_value)
    end

    group[sigmoid_name] = 1.0 / (1.0 + math.exp(-group[norm_name]))
end

local function ShiftMetric(group, field_name, delta)
    if group[field_name] == nil then
        return
    end

    group[field_name] = group[field_name] + delta
    RecomputeMetric(group, field_name)
end

local function GetScore(group, field_name)
    local sigmoid_value = group[field_name .. "_sigmoid"]
    if sigmoid_value ~= nil then
        return sigmoid_value
    end

    local norm_value = group[field_name .. "_norm"]
    if norm_value ~= nil then
        return norm_value
    end

    return 0.0
end

local function HighBestNeed(group, field_name)
    return 1.0 - GetScore(group, field_name)
end

local function LowBestNeed(group, field_name)
    return GetScore(group, field_name)
end

local function Average(...)
    local values = { ... }
    local total = 0.0

    for i = 1, #values do
        total = total + values[i]
    end

    return total / #values
end

Actions.TaxCut = {
    tax_rate_change = -2.00,
    duration_months = 12,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.government_HighBest, "approval_rating") > 0.0
            or HighBestNeed(usa.economy_HighBest, "median_household_income") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            HighBestNeed(usa.government_HighBest, "approval_rating"),
            HighBestNeed(usa.economy_HighBest, "median_household_income")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        local relief_strength = math.abs(Actions.TaxCut.tax_rate_change)
        ShiftMetric(usa.government_HighBest, "approval_rating", relief_strength * 0.30)
        ShiftMetric(usa.economy_HighBest, "median_household_income", relief_strength * 250.0)
    end,

    After = function(world, country)
    end,
}

Actions.TariffIncrease = {
    tariff_rate_change = 5.00,
    target_import_share = 0.18,
    duration_months = 12,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return LowBestNeed(usa.resources_LowBest, "co2_emissions_mt") > 0.0
            or HighBestNeed(usa.economy_HighBest, "exports") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            LowBestNeed(usa.resources_LowBest, "co2_emissions_mt"),
            1.0 - HighBestNeed(usa.economy_HighBest, "exports")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.resources_LowBest, "co2_emissions_mt", -Actions.TariffIncrease.target_import_share * 100.0)
        ShiftMetric(usa.economy_HighBest, "exports", -Actions.TariffIncrease.tariff_rate_change * 10000000000.0)
    end,

    After = function(world, country)
    end,
}

Actions.InfrastructureAct = {
    annual_budget = 120000000000,
    duration_months = 24,
    road_km_target = 25000,
    bridge_projects = 3500,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.infrastructure_HighBest, "road_km") > 0.0
            or HighBestNeed(usa.infrastructure_HighBest, "major_ports") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            HighBestNeed(usa.infrastructure_HighBest, "road_km"),
            HighBestNeed(usa.infrastructure_HighBest, "major_ports")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.infrastructure_HighBest, "road_km", Actions.InfrastructureAct.road_km_target)
        ShiftMetric(usa.infrastructure_HighBest, "major_ports", math.floor(Actions.InfrastructureAct.bridge_projects / 250))
    end,

    After = function(world, country)
    end,
}

Actions.DefenseExpansion = {
    annual_budget = 55000000000,
    duration_months = 24,
    recruit_target = 25000,
    ship_target = 6,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.military_HighBest, "active_personnel") > 0.0
            or HighBestNeed(usa.military_HighBest, "carriers") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            HighBestNeed(usa.military_HighBest, "active_personnel"),
            HighBestNeed(usa.military_HighBest, "carriers")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.military_HighBest, "active_personnel", Actions.DefenseExpansion.recruit_target)
        ShiftMetric(usa.military_HighBest, "carriers", Actions.DefenseExpansion.ship_target)
    end,

    After = function(world, country)
    end,
}

Actions.EnergyPermit = {
    oil_bpd_change = 250000,
    gas_bcf_day_change = 1.50,
    duration_months = 18,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.infrastructure_HighBest, "electricity_access_pct") > 0.0
            or LowBestNeed(usa.resources_LowBest, "co2_emissions_mt") < 1.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            HighBestNeed(usa.infrastructure_HighBest, "electricity_access_pct"),
            1.0 - LowBestNeed(usa.resources_LowBest, "co2_emissions_mt")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.resources_LowBest, "co2_emissions_mt", Actions.EnergyPermit.oil_bpd_change / 10000.0)
        ShiftMetric(usa.infrastructure_HighBest, "electricity_access_pct", Actions.EnergyPermit.gas_bcf_day_change * 0.20)
    end,

    After = function(world, country)
    end,
}

Actions.ImmigrationReform = {
    annual_net_migration_change = 350000,
    visa_cap_change = 200000,
    duration_months = 24,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.education_HighBest, "college_students") > 0.0
            or HighBestNeed(usa.economy_HighBest, "labor_force") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            HighBestNeed(usa.education_HighBest, "college_students"),
            HighBestNeed(usa.economy_HighBest, "labor_force")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.education_HighBest, "college_students", Actions.ImmigrationReform.visa_cap_change)
        ShiftMetric(usa.economy_HighBest, "labor_force", Actions.ImmigrationReform.annual_net_migration_change)
    end,

    After = function(world, country)
    end,
}

Actions.EducationGrant = {
    annual_budget = 45000000000,
    duration_months = 24,
    graduation_rate_change = 1.20,
    stem_slots = 150000,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.education_HighBest, "education_spending_pct_gdp") > 0.0
            or HighBestNeed(usa.education_HighBest, "high_school_graduation_rate") > 0.0
            or HighBestNeed(usa.education_HighBest, "stem_graduates_yearly") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            HighBestNeed(usa.education_HighBest, "education_spending_pct_gdp"),
            HighBestNeed(usa.education_HighBest, "high_school_graduation_rate"),
            HighBestNeed(usa.education_HighBest, "stem_graduates_yearly")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.education_HighBest, "education_spending_pct_gdp", Actions.EducationGrant.annual_budget / 100000000000.0)
        ShiftMetric(usa.education_HighBest, "high_school_graduation_rate", Actions.EducationGrant.graduation_rate_change)
        ShiftMetric(usa.education_HighBest, "stem_graduates_yearly", Actions.EducationGrant.stem_slots)
    end,

    After = function(world, country)
    end,
}

Actions.HealthSubsidy = {
    annual_budget = 60000000000,
    duration_months = 24,
    insured_rate_change = 1.50,
    drug_price_change = -3.00,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.government_HighBest, "approval_rating") > 0.0
            or LowBestNeed(usa.demography_LowBest, "infant_mortality") > 0.0
            or LowBestNeed(usa.demography_LowBest, "death_rate") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            HighBestNeed(usa.government_HighBest, "approval_rating"),
            LowBestNeed(usa.demography_LowBest, "infant_mortality"),
            LowBestNeed(usa.demography_LowBest, "death_rate")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.government_HighBest, "approval_rating", Actions.HealthSubsidy.insured_rate_change * 0.25)
        ShiftMetric(usa.demography_LowBest, "infant_mortality", Actions.HealthSubsidy.drug_price_change * 0.20)
        ShiftMetric(usa.demography_LowBest, "death_rate", Actions.HealthSubsidy.drug_price_change * 0.05)
    end,

    After = function(world, country)
    end,
}

Actions.ChipAct = {
    annual_budget = 30000000000,
    duration_months = 36,
    fab_projects = 8,
    rnd_budget = 12000000000,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.education_HighBest, "stem_graduates_yearly") > 0.0
            or HighBestNeed(usa.economy_HighBest, "gdp_current") > 0.0
            or HighBestNeed(usa.infrastructure_HighBest, "data_centers") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            HighBestNeed(usa.education_HighBest, "stem_graduates_yearly"),
            HighBestNeed(usa.economy_HighBest, "gdp_current"),
            HighBestNeed(usa.infrastructure_HighBest, "data_centers")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.education_HighBest, "stem_graduates_yearly", math.floor(Actions.ChipAct.rnd_budget / 1000000.0))
        ShiftMetric(usa.economy_HighBest, "gdp_current", Actions.ChipAct.annual_budget * 0.20)
        ShiftMetric(usa.infrastructure_HighBest, "data_centers", Actions.ChipAct.fab_projects * 25)
    end,

    After = function(world, country)
    end,
}

Actions.BorderSecurity = {
    annual_budget = 25000000000,
    duration_months = 24,
    patrol_hires = 8000,
    detention_capacity = 15000,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.infrastructure_HighBest, "major_ports") > 0.0
            or HighBestNeed(usa.infrastructure_HighBest, "airports") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            HighBestNeed(usa.infrastructure_HighBest, "major_ports"),
            HighBestNeed(usa.infrastructure_HighBest, "airports")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.infrastructure_HighBest, "major_ports", math.floor(Actions.BorderSecurity.patrol_hires / 2000))
        ShiftMetric(usa.infrastructure_HighBest, "airports", math.floor(Actions.BorderSecurity.detention_capacity / 5000))
    end,

    After = function(world, country)
    end,
}

Actions.HousingCredit = {
    annual_budget = 40000000000,
    duration_months = 24,
    unit_target = 800000,
    permit_streamline = 1,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.infrastructure_HighBest, "housing_units") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.infrastructure_HighBest, "housing_units")
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.infrastructure_HighBest, "housing_units", Actions.HousingCredit.unit_target)
    end,

    After = function(world, country)
    end,
}

Actions.EmergencyOilRelease = {
    barrels_release = 60000000,
    duration_days = 90,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return LowBestNeed(usa.economy_LowBest, "inflation_rate") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return LowBestNeed(usa.economy_LowBest, "inflation_rate")
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.economy_LowBest, "inflation_rate", -Actions.EmergencyOilRelease.barrels_release / 200000000.0)
    end,

    After = function(world, country)
    end,
}

Actions.TradeDeal = {
    export_change_pct = 2.50,
    import_change_pct = 1.20,
    duration_months = 24,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.economy_HighBest, "exports") > 0.0
            or HighBestNeed(usa.infrastructure_HighBest, "major_ports") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            HighBestNeed(usa.economy_HighBest, "exports"),
            HighBestNeed(usa.infrastructure_HighBest, "major_ports")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.economy_HighBest, "exports", Actions.TradeDeal.export_change_pct * 15000000000.0)
        ShiftMetric(usa.infrastructure_HighBest, "major_ports", math.ceil(Actions.TradeDeal.import_change_pct))
    end,

    After = function(world, country)
    end,
}

Actions.DisasterRelief = {
    emergency_budget = 50000000000,
    duration_months = 12,
    state_count = 5,

    Condition = function(world, country)
        local usa = GetUSA(world, country)
        return HighBestNeed(usa.infrastructure_HighBest, "safe_water_access_pct") > 0.0
            or HighBestNeed(usa.government_HighBest, "approval_rating") > 0.0
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        return Average(
            HighBestNeed(usa.infrastructure_HighBest, "safe_water_access_pct"),
            HighBestNeed(usa.government_HighBest, "approval_rating")
        )
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)
        ShiftMetric(usa.infrastructure_HighBest, "safe_water_access_pct", Actions.DisasterRelief.state_count * 0.15)
        ShiftMetric(usa.government_HighBest, "approval_rating", 0.25)
    end,

    After = function(world, country)
    end,
}

Actions.SmallEconomicCrisis = {
    duration_months = 6,
    gdp_real_growth_change = -0.60,
    unemployment_rate_change = 0.45,
    inflation_rate_change = 0.35,
    budget_balance_change = -120000000000,
    poverty_rate_change = 0.30,
    approval_rating_change = -1.20,

    Condition = function(world, country)
        local usa = GetUSA(world, country)

        print("[SmallEconomicCrisis] checking condition")
        print("[SmallEconomicCrisis] gdp_real_growth =", usa.economy_HighBest.gdp_real_growth)
        print("[SmallEconomicCrisis] unemployment_rate =", usa.economy_LowBest.unemployment_rate)
        print("[SmallEconomicCrisis] inflation_rate =", usa.economy_LowBest.inflation_rate)
        print("[SmallEconomicCrisis] budget_balance =", usa.economy_LowBest.budget_balance)

        return usa.economy_HighBest.gdp_real_growth < 2.00
            or usa.economy_LowBest.unemployment_rate > 4.50
            or usa.economy_LowBest.inflation_rate > 3.50
            or usa.economy_LowBest.budget_balance < -1000000000000
    end,

    Utility = function(world, country)
        local usa = GetUSA(world, country)
        local score = 0.0

        if usa.economy_HighBest.gdp_real_growth < 2.00 then
            score = score + math.min(1.0, (2.00 - usa.economy_HighBest.gdp_real_growth) / 2.00)
        end

        if usa.economy_LowBest.unemployment_rate > 4.50 then
            score = score + math.min(1.0, (usa.economy_LowBest.unemployment_rate - 4.50) / 3.00)
        end

        if usa.economy_LowBest.inflation_rate > 3.50 then
            score = score + math.min(1.0, (usa.economy_LowBest.inflation_rate - 3.50) / 3.00)
        end

        if usa.economy_LowBest.budget_balance < -1000000000000 then
            score = score + math.min(1.0, math.abs(usa.economy_LowBest.budget_balance + 1000000000000) / 1000000000000)
        end

        return score / 4.0
    end,

    Execute = function(world, country)
        local usa = GetUSA(world, country)

        print("[SmallEconomicCrisis] execute start")
        print("[SmallEconomicCrisis] before gdp_real_growth =", usa.economy_HighBest.gdp_real_growth)
        print("[SmallEconomicCrisis] before unemployment_rate =", usa.economy_LowBest.unemployment_rate)
        print("[SmallEconomicCrisis] before inflation_rate =", usa.economy_LowBest.inflation_rate)
        print("[SmallEconomicCrisis] before budget_balance =", usa.economy_LowBest.budget_balance)
        print("[SmallEconomicCrisis] before poverty_rate =", usa.economy_LowBest.poverty_rate)
        print("[SmallEconomicCrisis] before approval_rating =", usa.government_HighBest.approval_rating)

        ShiftMetric(usa.economy_HighBest, "gdp_real_growth", Actions.SmallEconomicCrisis.gdp_real_growth_change)
        ShiftMetric(usa.economy_LowBest, "unemployment_rate", Actions.SmallEconomicCrisis.unemployment_rate_change)
        ShiftMetric(usa.economy_LowBest, "inflation_rate", Actions.SmallEconomicCrisis.inflation_rate_change)
        ShiftMetric(usa.economy_LowBest, "budget_balance", Actions.SmallEconomicCrisis.budget_balance_change)
        ShiftMetric(usa.economy_LowBest, "poverty_rate", Actions.SmallEconomicCrisis.poverty_rate_change)
        ShiftMetric(usa.government_HighBest, "approval_rating", Actions.SmallEconomicCrisis.approval_rating_change)

        print("[SmallEconomicCrisis] after gdp_real_growth =", usa.economy_HighBest.gdp_real_growth)
        print("[SmallEconomicCrisis] after unemployment_rate =", usa.economy_LowBest.unemployment_rate)
        print("[SmallEconomicCrisis] after inflation_rate =", usa.economy_LowBest.inflation_rate)
        print("[SmallEconomicCrisis] after budget_balance =", usa.economy_LowBest.budget_balance)
        print("[SmallEconomicCrisis] after poverty_rate =", usa.economy_LowBest.poverty_rate)
        print("[SmallEconomicCrisis] after approval_rating =", usa.government_HighBest.approval_rating)
        print("[SmallEconomicCrisis] execute end")
    end,

    After = function(world, country)
    end,
}

return Actions

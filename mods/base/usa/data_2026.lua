-- 미국 경제·군사 2026 상세 통계
Country "USA" {
    economy = {
        -- UNITED STATES ECONOMY + MILITARY DATA (2026 기준)
        -- 참고 출처: BEA, CBO, Federal Reserve, IMF, Treasury,
        -- Global Firepower 2026, DMDC, WorldPowerStats
        real_gdp_trillion_usd = Const { value = 25.40, min = 0.00, max = 40.00, best = "high" },
        real_gdp_growth_rate_percent = Const { value = 2.10, min = -10.00, max = 10.00, best = "high" },
        personal_income_growth_percent = Const { value = 0.70, min = -5.00, max = 5.00, best = "high" },
        business_investment_growth_percent = Const { value = 10.00, min = -20.00, max = 20.00, best = "high" },
        real_wage_growth_percent = Const { value = 0.30, min = -10.00, max = 10.00, best = "high" },
        labor_productivity_growth_percent = Const { value = 2.25, min = -5.00, max = 6.00, best = "high" },
        employment_cost_index_growth_percent = Const { value = 3.40, min = 0.00, max = 15.00, best = "high" },
        average_hourly_earnings_growth_percent = Const { value = 3.50, min = 0.00, max = 15.00, best = "high" },
        inflation_pce_percent = Const { value = 2.70, min = -5.00, max = 20.00, best = "low" },
        core_pce_inflation_percent = Const { value = 2.80, min = -5.00, max = 20.00, best = "low" },
        unemployment_rate_percent = Const { value = 4.60, min = 0.00, max = 25.00, best = "low" },
        federal_funds_rate_percent = Const { value = 4.25, min = 0.00, max = 20.00, best = "low" },
        ten_year_treasury_yield_percent = Const { value = 4.40, min = 0.00, max = 15.00, best = "low" },
        federal_deficit_gdp_percent = Const { value = 5.80, min = 0.00, max = 20.00, best = "low" },
        federal_deficit_trillion_usd = Const { value = 1.90, min = 0.00, max = 5.00, best = "low" },
        current_account_deficit_billion_usd = Const { value = 226.80, min = 0.00, max = 1000.00, best = "low" },
        debt_to_gdp_percent = Const { value = 124.00, min = 0.00, max = 200.00, best = "low" },
        effective_tariff_rate_percent = Const { value = 7.50, min = 0.00, max = 50.00, best = "low" },
        goods_trade_deficit_gdp_percent = Const { value = 3.50, min = 0.00, max = 15.00, best = "low" },
    },

    labor_market = {
        initial_unemployment_claims_index = Const { value = 30.00, min = 0.00, max = 100.00, best = "low" },
        layoff_rate_percent = Const { value = 1.00, min = 0.00, max = 10.00, best = "low" },
        hires_rate_percent = Const { value = 3.50, min = 0.00, max = 15.00, best = "high" },
        job_openings_millions = Const { value = 7.20, min = 0.00, max = 15.00, best = "high" },
    },

    defense_budget = {
        total_defense_budget_billion_usd = Const { value = 961.60, min = 0.00, max = 1500.00, best = "high" },
        global_military_spending_share_percent = Const { value = 32.00, min = 0.00, max = 100.00, best = "high" },
        airforce_budget_billion_usd = Const { value = 301.10, min = 0.00, max = 500.00, best = "high" },
        navy_budget_billion_usd = Const { value = 292.20, min = 0.00, max = 500.00, best = "high" },
        nuclear_modernization_total_trillion_usd = Const { value = 1.70, min = 0.00, max = 3.00, best = "high" },
    },

    military_personnel = {
        total_active_duty = Const { value = 1390000, min = 0, max = 3000000, best = "high" },
        total_reserve = Const { value = 442000, min = 0, max = 1000000, best = "high" },
        national_guard = Const { value = 433990, min = 0, max = 1000000, best = "high" },
        troops_overseas = Const { value = 170000, min = 0, max = 500000, best = "high" },
        army_personnel = Const { value = 455824, min = 0, max = 1000000, best = "high" },
        navy_personnel = Const { value = 341496, min = 0, max = 1000000, best = "high" },
        airforce_personnel = Const { value = 318983, min = 0, max = 1000000, best = "high" },
        marine_corps_personnel = Const { value = 177000, min = 0, max = 500000, best = "high" },
    },

    military_global_rank = {
        gfp_power_index_score = Const { value = 0.0741, min = 0.0000, max = 5.0000, best = "low" },
        gfp_world_rank = Const { value = 1, min = 1, max = 145, best = "low" },
    },

    army_equipment_count = {
        -- 육군 (ARMY) - 장비 보유 갯수
        main_battle_tanks_count = Const { value = 4657, min = 0, max = 15000, best = "high" },
        armored_vehicles_count = Const { value = 39223, min = 0, max = 100000, best = "high" },
        bradley_ifv_apc_count = Const { value = 28000, min = 0, max = 50000, best = "high" },
        artillery_pieces_count = Const { value = 1498, min = 0, max = 10000, best = "high" },
        army_helicopters_count = Const { value = 4000, min = 0, max = 10000, best = "high" },
    },

    army_equipment_index = {
        -- 장비 지표 (10줄 이내)
        army_armor_index_score = Const { value = 78.00, min = 0.00, max = 100.00, best = "high" },
        army_mobility_index_score = Const { value = 82.00, min = 0.00, max = 100.00, best = "high" },
        army_firepower_index_score = Const { value = 85.00, min = 0.00, max = 100.00, best = "high" },
        army_modernization_index_score = Const { value = 74.00, min = 0.00, max = 100.00, best = "high" },
    },

    airforce_equipment_count = {
        -- 공군 (AIR FORCE) - 장비 보유 갯수
        total_aircraft_count = Const { value = 13247, min = 0, max = 20000, best = "high" },
        fighter_jets_count = Const { value = 1854, min = 0, max = 5000, best = "high" },
        f35_fleet_count = Const { value = 300, min = 0, max = 2500, best = "high" },
        f35_on_order_count = Const { value = 1453, min = 0, max = 2500, best = "high" },
        b21_raider_on_order_count = Const { value = 100, min = 0, max = 200, best = "high" },
        kc46_tanker_on_order_count = Const { value = 113, min = 0, max = 300, best = "high" },
        helicopters_count = Const { value = 5463, min = 0, max = 10000, best = "high" },
    },

    airforce_equipment_index = {
        -- 장비 지표 (10줄 이내)
        airforce_air_superiority_index_score = Const { value = 95.00, min = 0.00, max = 100.00, best = "high" },
        airforce_stealth_capability_index_score = Const { value = 90.00, min = 0.00, max = 100.00, best = "high" },
        airforce_strategic_bomber_index_score = Const { value = 92.00, min = 0.00, max = 100.00, best = "high" },
        airforce_modernization_index_score = Const { value = 80.00, min = 0.00, max = 100.00, best = "high" },
    },

    navy_equipment_count = {
        -- 해군 (NAVY) - 장비 보유 갯수
        total_ships_count = Const { value = 472, min = 0, max = 1000, best = "high" },
        aircraft_carriers_count = Const { value = 11, min = 0, max = 20, best = "high" },
        nimitz_class_carriers_count = Const { value = 10, min = 0, max = 20, best = "high" },
        ford_class_carriers_count = Const { value = 1, min = 0, max = 12, best = "high" },
        submarines_count = Const { value = 68, min = 0, max = 200, best = "high" },
        ohio_class_ssbn_count = Const { value = 14, min = 0, max = 30, best = "high" },
        fa18_super_hornet_count = Const { value = 550, min = 0, max = 1500, best = "high" },
    },

    navy_equipment_index = {
        -- 장비 지표 (10줄 이내)
        navy_carrier_power_index_score = Const { value = 98.00, min = 0.00, max = 100.00, best = "high" },
        navy_submarine_power_index_score = Const { value = 88.00, min = 0.00, max = 100.00, best = "high" },
        navy_power_projection_index_score = Const { value = 96.00, min = 0.00, max = 100.00, best = "high" },
        navy_modernization_index_score = Const { value = 76.00, min = 0.00, max = 100.00, best = "high" },
    },

    nuclear = {
        -- 핵전력 (NUCLEAR)
        total_nuclear_stockpile_count = Const { value = 5550, min = 0, max = 10000, best = "high" },
        deployed_warheads_count = Const { value = 1700, min = 0, max = 5000, best = "high" },
        reserve_inactive_stockpile_count = Const { value = 3850, min = 0, max = 10000, best = "low" },
    },

    global_presence = {
        -- 자원 및 기지 (RESOURCES & BASES)
        overseas_installations_count = Const { value = 800, min = 0, max = 2000, best = "high" },
        countries_with_troops_count = Const { value = 80, min = 0, max = 200, best = "high" },
        special_operations_active_countries_count = Const { value = 80, min = 0, max = 200, best = "high" },
    },

    resources = {
        oil_import_dependency_percent = Const { value = 10.00, min = 0.00, max = 100.00, best = "low" },
        co2_emissions_mt = Const { value = 4800.00, min = 0.00, max = 15000.00, best = "low" },
    },
}

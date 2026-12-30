-- 아르카넬 마법왕국
Country "Magic" {
    kingdom_info = {
        -- 아르카넬 마법왕국 (Kingdom of Arcanelle) 시뮬레이션 설정
        -- 대륙 서부, 별의 숲(Starwood Forest) 접경에 위치한 마법 왕국
        name = "Kingdom of Arcanelle",
        founded_year = 742,
        capital = "Lumenthal",
        ruling_house = "HouseVeyrathorn",
        current_monarch = "QueesoldeVeyrathorn III",
        government_type = "Magocracy",
    },

    government = {
        approval_rating = Const { value = 63.50, min = 0.00, max = 100.00, best = "high" },
        tax_burden_index = Const { value = 41.20, min = 0.00, max = 100.00, best = "low" },
    },

    magic = {
        mana_saturation = Const { value = 78.30, min = 0.00, max = 100.00, best = "high" },
        forbidden_magic_incidents = Const { value = 12, min = 0, max = 500, best = "low" },
    },

    population = {
        total_population = Const { value = 1850000, min = 0, max = 5000000, best = "low" },
        mage_population_ratio = Const { value = 14.70, min = 0.00, max = 100.00, best = "high" },
    },

    economy = {
        gdp_gold_standard = Const { value = 2340000000, min = 0, max = 10000000000, best = "high" },
        inflation_rate = Const { value = 3.40, min = -10.00, max = 50.00, best = "low" },
    },

    military = {
        royal_battlemage_corps_strength = Const { value = 71.00, min = 0.00, max = 100.00, best = "high" },
        border_conflict_frequency = Const { value = 8, min = 0, max = 100, best = "low" },
    },

    environment = {
        starwood_forest_health = Const { value = 69.50, min = 0.00, max = 100.00, best = "high" },
        leyline_instability = Const { value = 22.00, min = 0.00, max = 100.00, best = "low" },
    },

    diplomacy = {
        neighboring_realms_relations = Const { value = 58.90, min = 0.00, max = 100.00, best = "high" },
        active_trade_disputes = Const { value = 3, min = 0, max = 50, best = "low" },
    },

    culture = {
        festival_of_stars_attendance = Const { value = 88.00, min = 0.00, max = 100.00, best = "high" },
    },

    infrastructure = {
        teleportation_network_coverage = Const { value = 44.60, min = 0.00, max = 100.00, best = "high" },
        crumbling_ward_sites = Const { value = 17, min = 0, max = 200, best = "low" },
    },
}

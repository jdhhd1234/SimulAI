Actions "Magic" {
    -- 마나 사용세 인하 - 마법사들의 부담을 줄여 지지율 상승, 세수 감소
    ManaTaxCut = { tax_rate_change = -3.00, duration_months = 12 },
    -- 외부 레이라인 자원 수입 관세 인상
    LeylineTariffIncrease = { tariff_rate_change = 6.00, target_import_share = 0.15, duration_months = 12 },
    -- 순간이동 네트워크 확충 사업
    TeleportNetworkAct = { annual_budget = 90000000, duration_months = 24, portal_nodes_target = 150, ward_gate_projects = 40 },
    -- 왕실 전투마법사단 증편
    BattlemageExpansion = { annual_budget = 65000000, duration_months = 24, recruit_target = 3000, dragon_wing_target = 4 },
    -- 아르카넬 마법학원 국고 지원 확대
    ArcaneAcademyFunding = { annual_budget = 40000000, duration_months = 36, scholarship_slots = 2000, research_grants = 150 },
    -- 금단 마법 단속 강화 (금지된 마법 사건 감소 목표)
    ForbiddenMagicCrackdown = { annual_budget = 20000000, duration_months = 18, inspector_recruit_target = 500, raid_operations_target = 200 },
    -- 별의 숲 보호 칙령 - 환경 지수 개선
    StarwoodConservationDecree = { annual_budget = 15000000, duration_months = 24, protected_area_km2 = 1200, ranger_recruit_target = 300 },
    -- 레이라인 불안정 지역 안정화 프로젝트
    LeylineStabilizationProject = { annual_budget = 35000000, duration_months = 18, stabilization_nodes = 80, mana_saturation_target_change = 5.00 },
    -- 왕실 축제 개최 - 단기 지지율 상승, 국고 지출
    RoyalWeddingFestival = { one_time_budget = 8000000, duration_months = 1, approval_rating_boost = 4.50 },
    -- 인접 왕국들에 외교 사절단 파견
    DiplomaticEnvoyMission = { annual_budget = 12000000, duration_months = 6, target_realms = 5, relations_target_change = 8.00 },
    -- 무역 분쟁 중재 - 활성 분쟁 건수 감소 목표
    TradeDisputeArbitration = { annual_budget = 5000000, duration_months = 6, disputes_resolved_target = 3 },
    -- 귀족 대상 세제 개편 - 세금 부담 지수 조정
    NobleTaxReform = { tax_rate_change = 4.00, duration_months = 12, affected_estates = 220 },
    -- 붕괴 위험 결계 시설 보수 사업
    WardInfrastructureRepair = { annual_budget = 22000000, duration_months = 18, sites_repaired_target = 17 },
    -- 대마법 토너먼트 개최 - 문화 지수 및 관광 수입 증대
    GrandTournamentDecree = { one_time_budget = 6000000, duration_months = 2, festival_attendance_target = 92.00 },
    -- 국경 분쟁 대응 비상 징집령
    EmergencyConscription = { annual_budget = 45000000, duration_months = 6, conscript_target = 10000, border_conflict_reduction_target = 3 },
}

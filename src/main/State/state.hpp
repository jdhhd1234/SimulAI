#pragma once
#include <map>
#include <optional>
#include <string>
#include <vector>

enum class VarKind
{
    Const, // 고정값
    Stock, // 누적량: Flow로만 변한다
    Flow,  // 1턴당 변화율: from에서 빠지고 to에 더해진다
    Aux,   // 매 스텝 수식으로 계산되는 보조변수
    Text
};

struct Variable
{
    std::string country, group, key;
    VarKind kind = VarKind::Const;
    double value = 0.0;
    std::string text;                 // Text 전용
    std::optional<double> min, max;   // 정규화 범위. 값을 제한하지는 않는다
    std::string best;                 // "high", "low" 또는 빈 문자열
    std::string expr;                 // Flow, Aux 전용
    std::string from, to;             // Flow 전용

    std::string Id() const { return country + "." + group + "." + key; }
};

struct Action
{
    std::string country, name;
    std::map<std::string, double> params;
};

struct WorldState
{
    std::string time_unit = "turn";
    int steps_per_turn = 1;
    int turn = 0;
    std::vector<Variable> Variables;
    std::vector<Action> Actions;
};

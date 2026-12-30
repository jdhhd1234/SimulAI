#pragma once
#include <string>
#include <unordered_map>
#include <vector>
#include "expression.hpp"

/*
시스템 동역학 루프 (Euler 적분). 한 스텝:
    1. 모든 Stock += dt * (유입 Flow - 유출 Flow)
    2. 새 Stock 값으로 Aux, Flow를 의존 순서대로 다시 계산
1턴 = steps_per_turn 스텝, dt = 1 / steps_per_turn
*/
class Engine
{
public:
    // 수식을 컴파일하고 초기 Aux, Flow를 계산한다. 모델이 잘못되면 std::runtime_error.
    // world는 Engine보다 오래 살아 있어야 한다.
    explicit Engine(WorldState &world);

    void RunTurn();

private:
    struct Equation
    {
        size_t target;
        Expression expression;
    };
    struct Transfer
    {
        size_t flow;
        int from, to; // -1이면 모델 바깥
    };

    size_t Resolve(const std::string &name, const Variable &scope) const;
    int ResolveStock(const std::string &name, const Variable &flow) const;
    void SortEquations(std::vector<Equation> unsorted);
    void Evaluate(double time);
    void CheckFinite(const Variable &var, double time) const;

    WorldState &world;
    std::unordered_map<std::string, size_t> index;
    std::vector<Equation> equations;
    std::vector<Transfer> transfers;
};

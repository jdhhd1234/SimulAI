#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <vector>
#include "src/main/State/state.hpp"

// 수식 문자열을 후위 표기 명령으로 한 번만 변환하고, 매 스텝에는 명령만 실행한다.
class Expression
{
public:
    using Resolver = std::function<size_t(const std::string &)>;

    // 문법 오류나 모르는 이름이면 std::runtime_error
    static Expression Parse(std::string_view source, const Resolver &resolve);

    double Eval(const std::vector<Variable> &vars, double time) const;
    const std::vector<size_t> &Dependencies() const { return deps; }

    static constexpr int MaxStack = 64;

    enum class Op : std::uint8_t
    {
        Number, Var, Time, Neg,
        Add, Sub, Mul, Div, Pow,
        Less, LessEq, Greater, GreaterEq, Equal, NotEqual,
        Abs, Sqrt, Exp, Log, Sigmoid,
        Min, Max, Clamp, If
    };

private:
    struct Instruction
    {
        Op op;
        double number = 0.0;
        size_t var = 0;
    };

    friend class ExpressionParser;
    std::vector<Instruction> code;
    std::vector<size_t> deps;
};

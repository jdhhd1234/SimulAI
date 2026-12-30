#include "expression.hpp"

#include <charconv>
#include <cmath>
#include <map>
#include <stdexcept>
#include <utility>

namespace
{
using Op = Expression::Op;

struct Function
{
    Op op;
    int args;
};

const std::map<std::string, Function> Functions = {
    {"abs", {Op::Abs, 1}}, {"sqrt", {Op::Sqrt, 1}}, {"exp", {Op::Exp, 1}},
    {"log", {Op::Log, 1}}, {"sigmoid", {Op::Sigmoid, 1}},
    {"min", {Op::Min, 2}}, {"max", {Op::Max, 2}},
    {"clamp", {Op::Clamp, 3}}, {"if", {Op::If, 3}},
};

bool IsDigit(char c) { return c >= '0' && c <= '9'; }
bool IsNameStart(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
}

// 우선순위: 비교 < 덧셈 < 곱셈 < 부호 < 거듭제곱
class ExpressionParser
{
public:
    ExpressionParser(std::string_view source, const Expression::Resolver &resolve)
        : src(source), resolve(resolve) {}

    Expression Run()
    {
        Compare();
        SkipSpace();
        if (pos != src.size())
            Fail("unexpected '" + std::string(1, src[pos]) + "'");
        return std::move(out);
    }

private:
    std::string_view src;
    const Expression::Resolver &resolve;
    Expression out;
    size_t pos = 0;
    int stack = 0;
    int nesting = 0;

    [[noreturn]] void Fail(const std::string &message) const
    {
        throw std::runtime_error(message + " at column " + std::to_string(pos + 1) + " in \"" + std::string(src) + "\"");
    }

    void SkipSpace()
    {
        while (pos < src.size() && (src[pos] == ' ' || src[pos] == '\t' || src[pos] == '\r' || src[pos] == '\n'))
            ++pos;
    }

    bool Accept(std::string_view token)
    {
        SkipSpace();
        if (src.substr(pos, token.size()) != token)
            return false;
        pos += token.size();
        return true;
    }

    void Expect(std::string_view token)
    {
        if (!Accept(token))
            Fail("expected '" + std::string(token) + "'");
    }

    void Emit(Op op, int args, double number = 0.0, size_t var = 0)
    {
        stack += 1 - args;
        if (stack > Expression::MaxStack)
            Fail("expression too complex");
        out.code.push_back({op, number, var});
    }

    void Compare()
    {
        Sum();
        // 두 글자 연산자를 먼저 검사해야 "<="가 "<"로 읽히지 않는다
        static const std::pair<const char *, Op> ops[] = {
            {"<=", Op::LessEq}, {">=", Op::GreaterEq}, {"==", Op::Equal},
            {"!=", Op::NotEqual}, {"<", Op::Less}, {">", Op::Greater}};
        for (const auto &[token, op] : ops)
        {
            if (Accept(token))
            {
                Sum();
                Emit(op, 2);
                return;
            }
        }
    }

    void Sum()
    {
        Product();
        while (true)
        {
            if (Accept("+")) { Product(); Emit(Op::Add, 2); }
            else if (Accept("-")) { Product(); Emit(Op::Sub, 2); }
            else return;
        }
    }

    void Product()
    {
        Unary();
        while (true)
        {
            if (Accept("*")) { Unary(); Emit(Op::Mul, 2); }
            else if (Accept("/")) { Unary(); Emit(Op::Div, 2); }
            else return;
        }
    }

    void Unary()
    {
        // 모드가 준 문자열이 C++ 호출 스택을 넘치게 하지 못하도록 막는다
        if (++nesting > 200)
            Fail("expression nested too deeply");
        if (Accept("-"))
        {
            Unary();
            Emit(Op::Neg, 1);
        }
        else
        {
            Primary();
            if (Accept("^"))
            {
                Unary();
                Emit(Op::Pow, 2);
            }
        }
        --nesting;
    }

    void Primary()
    {
        if (Accept("("))
        {
            Compare();
            Expect(")");
            return;
        }
        if (pos >= src.size())
            Fail("unexpected end");
        if (IsDigit(src[pos]) || src[pos] == '.')
        {
            double number = 0.0;
            auto [end, error] = std::from_chars(src.data() + pos, src.data() + src.size(), number);
            if (error != std::errc())
                Fail("bad number");
            pos = end - src.data();
            Emit(Op::Number, 0, number);
            return;
        }
        if (!IsNameStart(src[pos]))
            Fail("unexpected '" + std::string(1, src[pos]) + "'");

        const size_t start = pos;
        while (pos < src.size() && (IsNameStart(src[pos]) || IsDigit(src[pos]) || src[pos] == '.'))
            ++pos;
        const std::string name(src.substr(start, pos - start));

        if (Accept("("))
        {
            auto function = Functions.find(name);
            if (function == Functions.end())
                Fail("unknown function '" + name + "'");
            for (int i = 0; i < function->second.args; ++i)
            {
                if (i > 0)
                    Expect(",");
                Compare();
            }
            Expect(")");
            Emit(function->second.op, function->second.args);
        }
        else if (name == "time")
        {
            Emit(Op::Time, 0);
        }
        else
        {
            const size_t index = resolve(name);
            out.deps.push_back(index);
            Emit(Op::Var, 0, 0.0, index);
        }
    }
};

Expression Expression::Parse(std::string_view source, const Resolver &resolve)
{
    return ExpressionParser(source, resolve).Run();
}

double Expression::Eval(const std::vector<Variable> &vars, double time) const
{
    double s[MaxStack];
    int n = 0; // 파서가 MaxStack을 넘지 않음을 보장한다

    for (const Instruction &in : code)
    {
        switch (in.op)
        {
        case Op::Number: s[n++] = in.number; break;
        case Op::Var: s[n++] = vars[in.var].value; break;
        case Op::Time: s[n++] = time; break;

        case Op::Neg: s[n - 1] = -s[n - 1]; break;
        case Op::Abs: s[n - 1] = std::abs(s[n - 1]); break;
        case Op::Sqrt: s[n - 1] = std::sqrt(s[n - 1]); break;
        case Op::Exp: s[n - 1] = std::exp(s[n - 1]); break;
        case Op::Log: s[n - 1] = std::log(s[n - 1]); break;
        case Op::Sigmoid: s[n - 1] = 1.0 / (1.0 + std::exp(-s[n - 1])); break;

        case Op::Add: --n; s[n - 1] += s[n]; break;
        case Op::Sub: --n; s[n - 1] -= s[n]; break;
        case Op::Mul: --n; s[n - 1] *= s[n]; break;
        case Op::Div: --n; s[n - 1] /= s[n]; break;
        case Op::Pow: --n; s[n - 1] = std::pow(s[n - 1], s[n]); break;
        case Op::Less: --n; s[n - 1] = s[n - 1] < s[n]; break;
        case Op::LessEq: --n; s[n - 1] = s[n - 1] <= s[n]; break;
        case Op::Greater: --n; s[n - 1] = s[n - 1] > s[n]; break;
        case Op::GreaterEq: --n; s[n - 1] = s[n - 1] >= s[n]; break;
        case Op::Equal: --n; s[n - 1] = s[n - 1] == s[n]; break;
        case Op::NotEqual: --n; s[n - 1] = s[n - 1] != s[n]; break;
        case Op::Min: --n; s[n - 1] = std::fmin(s[n - 1], s[n]); break;
        case Op::Max: --n; s[n - 1] = std::fmax(s[n - 1], s[n]); break;

        case Op::Clamp: n -= 2; s[n - 1] = std::fmin(std::fmax(s[n - 1], s[n]), s[n + 1]); break;
        case Op::If: n -= 2; s[n - 1] = s[n - 1] != 0.0 ? s[n] : s[n + 1]; break;
        }
    }
    return s[0];
}

#include "engine.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

Engine::Engine(WorldState &world) : world(world)
{
    if (world.steps_per_turn < 1)
        throw std::runtime_error("steps_per_turn must be 1 or more");

    for (size_t i = 0; i < world.Variables.size(); ++i)
    {
        if (!index.emplace(world.Variables[i].Id(), i).second)
            throw std::runtime_error("duplicate variable: " + world.Variables[i].Id());
    }

    std::vector<Equation> unsorted;
    for (size_t i = 0; i < world.Variables.size(); ++i)
    {
        const Variable &var = world.Variables[i];
        if (var.kind != VarKind::Flow && var.kind != VarKind::Aux)
        {
            CheckFinite(var, 0.0);
            continue;
        }
        try
        {
            unsorted.push_back({i, Expression::Parse(var.expr, [&](const std::string &name)
                                                     { return Resolve(name, var); })});
            if (var.kind == VarKind::Flow)
            {
                if (var.from.empty() && var.to.empty())
                    throw std::runtime_error("flow needs 'from' or 'to'");
                transfers.push_back({i, ResolveStock(var.from, var), ResolveStock(var.to, var)});
            }
        }
        catch (const std::runtime_error &e)
        {
            throw std::runtime_error(var.Id() + ": " + e.what());
        }
    }
    SortEquations(std::move(unsorted));
    Evaluate(world.turn);
}

// 가까운 범위부터 찾는다: 같은 그룹 -> 같은 국가(group.key) -> 전체(country.group.key)
size_t Engine::Resolve(const std::string &name, const Variable &scope) const
{
    for (const std::string &id : {scope.country + "." + scope.group + "." + name, scope.country + "." + name, name})
    {
        auto found = index.find(id);
        if (found == index.end())
            continue;
        if (world.Variables[found->second].kind == VarKind::Text)
            throw std::runtime_error("'" + name + "' is text, not a number");
        return found->second;
    }
    throw std::runtime_error("unknown variable '" + name + "'");
}

int Engine::ResolveStock(const std::string &name, const Variable &flow) const
{
    if (name.empty())
        return -1;
    const size_t i = Resolve(name, flow);
    if (world.Variables[i].kind != VarKind::Stock)
        throw std::runtime_error("'" + name + "' is not a Stock");
    return static_cast<int>(i);
}

void Engine::SortEquations(std::vector<Equation> unsorted)
{
    std::unordered_map<size_t, size_t> position; // 변수 번호 -> unsorted 위치
    for (size_t i = 0; i < unsorted.size(); ++i)
        position[unsorted[i].target] = i;

    std::vector<int> waiting(unsorted.size(), 0);
    std::vector<std::vector<size_t>> users(unsorted.size());
    for (size_t i = 0; i < unsorted.size(); ++i)
    {
        for (size_t dep : unsorted[i].expression.Dependencies())
        {
            if (auto found = position.find(dep); found != position.end())
            {
                users[found->second].push_back(i);
                ++waiting[i];
            }
        }
    }

    std::vector<size_t> ready;
    for (size_t i = 0; i < unsorted.size(); ++i)
        if (waiting[i] == 0)
            ready.push_back(i);

    for (size_t next = 0; next < ready.size(); ++next)
        for (size_t user : users[ready[next]])
            if (--waiting[user] == 0)
                ready.push_back(user);

    if (ready.size() != unsorted.size())
    {
        std::string names;
        for (size_t i = 0; i < unsorted.size(); ++i)
            if (waiting[i] > 0)
                names += " " + world.Variables[unsorted[i].target].Id();
        throw std::runtime_error("circular equations (a feedback loop must pass through a Stock):" + names);
    }

    for (size_t i : ready)
        equations.push_back(std::move(unsorted[i]));
}

void Engine::CheckFinite(const Variable &var, double time) const
{
    if (!std::isfinite(var.value))
        throw std::runtime_error(var.Id() + " is not a finite number at time " + std::to_string(time));
}

void Engine::Evaluate(double time)
{
    for (const Equation &equation : equations)
    {
        Variable &var = world.Variables[equation.target];
        var.value = equation.expression.Eval(world.Variables, time);
        CheckFinite(var, time);
    }
}

void Engine::RunTurn()
{
    const double dt = 1.0 / world.steps_per_turn;
    for (int step = 1; step <= world.steps_per_turn; ++step)
    {
        const double time = world.turn + step * dt;
        for (const Transfer &t : transfers)
        {
            const double amount = world.Variables[t.flow].value * dt;
            if (t.from >= 0)
                world.Variables[t.from].value -= amount;
            if (t.to >= 0)
                world.Variables[t.to].value += amount;
        }
        for (const Transfer &t : transfers)
        {
            if (t.from >= 0)
                CheckFinite(world.Variables[t.from], time);
            if (t.to >= 0)
                CheckFinite(world.Variables[t.to], time);
        }
        Evaluate(time);
    }
    ++world.turn;
}

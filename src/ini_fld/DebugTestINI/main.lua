
local current_dir = debug.getinfo(1).source:match("@?(.*[/\\])")
if current_dir then
    package.path = current_dir .. "?.lua;" .. package.path
end

local USAActions = require("Lua.Action.action_usa")

function MainRunningEvent(world)
    local country_index = 1
    local crisis_action = USAActions.SmallEconomicCrisis

    print("[MainRunningEvent] start")

    if crisis_action == nil then
        print("[MainRunningEvent] SmallEconomicCrisis action is nil")
        return
    end

    if crisis_action.Condition ~= nil and not crisis_action.Condition(world, country_index) then
        print("[MainRunningEvent] SmallEconomicCrisis condition=false")
        return
    end

    print("[MainRunningEvent] SmallEconomicCrisis condition=true")

    if crisis_action.Execute ~= nil then
        print("[MainRunningEvent] executing SmallEconomicCrisis")
        crisis_action.Execute(world, country_index)
        print("[MainRunningEvent] executed SmallEconomicCrisis")
    end
end

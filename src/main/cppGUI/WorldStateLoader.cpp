#include "gui_main.hpp"
#include "src/main/State/state.hpp"

// Variables는 country.group.key 순으로 정렬되어 있어 같은 묶음이 항상 이어진다
void MainImGUI::GUIWorldStateTree(const WorldState &WS)
{
    const auto &vars = WS.Variables;
    size_t i = 0;
    while (i < vars.size())
    {
        const std::string &country = vars[i].country;
        const bool country_open = ImGui::TreeNode(country.c_str());
        while (i < vars.size() && vars[i].country == country)
        {
            const std::string &group = vars[i].group;
            const bool group_open = country_open && ImGui::TreeNode(group.c_str());
            for (; i < vars.size() && vars[i].country == country && vars[i].group == group; ++i)
            {
                if (!group_open)
                    continue;
                if (vars[i].kind == VarKind::Text)
                    ImGui::Text("%s: %s", vars[i].key.c_str(), vars[i].text.c_str());
                else
                    ImGui::Text("%s: %.8g", vars[i].key.c_str(), vars[i].value);
            }
            if (group_open)
                ImGui::TreePop();
        }
        if (country_open)
            ImGui::TreePop();
    }
}

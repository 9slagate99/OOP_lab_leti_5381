#include "core/menus/RankUpMenu.h"
#include <memory>
#include "core/entities/robot/Robot.h"
#include "core/entities/robot/abilities/Ability.h"
#include "core/entities/robot/abilities/AbilityFactory.h"
#include "core/input/InputSystem.h"
#include "renderer/Renderer.h"

void RankUpMenu::ProcessPendingRankUps(Robot& robot, InputSystem& input_system,
                                       Renderer& renderer, bool allow_upgrades) const {
    int rank_ups = robot.ConsumePendingRankUps();
    for (int i = 0; i < rank_ups; ++i) {
        HandleRankUp(robot, input_system, renderer, allow_upgrades);
    }
}

void RankUpMenu::HandleRankUp(Robot& robot, InputSystem& input_system,
                              Renderer& renderer, bool allow_upgrades) const {
    std::vector<std::string> descriptions;
    std::vector<Action> actions;
    AddNewAbilityOptions(robot, descriptions, actions);
    if (allow_upgrades) {
        AddUpgradeOptions(robot, descriptions, actions);
    }

    if (descriptions.empty()) {
        renderer.PrintMessage("No upgrades available.");
        return;
    }

    std::size_t index = presenter_.Choose("\n=== Rank Up! ===\nChoose an upgrade:",
                                          descriptions, input_system, renderer);
    actions[index]();
    renderer.PrintMessage("Upgrade applied.\n");
}


void RankUpMenu::AddNewAbilityOptions(Robot& robot, std::vector<std::string>& descriptions,
                                      std::vector<Action>& actions) const {
    AbilityFactory factory;
    for (const std::string& id : factory.GetAllAbilityIds()) {
        if (HasAbility(robot, id)) {
            continue;
        }
        std::unique_ptr<Ability> template_ability = factory.Create(id);
        descriptions.push_back("New ability: " + template_ability->GetName() + " [" +
                               template_ability->GetDescription() + "]");
        actions.push_back([&robot, factory, id]() {
            robot.AddAbility(factory.Create(id));
        });
    }
}

void RankUpMenu::AddUpgradeOptions(Robot& robot, std::vector<std::string>& descriptions,
                                   std::vector<Action>& actions) const {
    const auto& abilities = robot.GetAbilities();
    for (std::size_t i = 0; i < abilities.size(); ++i) {
        if (!abilities[i]->CanUpgrade()) {
            continue;
        }
        descriptions.push_back("Upgrade " + abilities[i]->GetName() + ": " +
                               abilities[i]->GetUpgradeDescription());
        actions.push_back([&robot, i]() { robot.UpgradeAbility(i); });
    }
}

bool RankUpMenu::HasAbility(const Robot& robot, const std::string& ability_id) const {
    for (const auto& ability : robot.GetAbilities()) {
        if (ability->GetAbilityId() == ability_id) {
            return true;
        }
    }
    return false;
}
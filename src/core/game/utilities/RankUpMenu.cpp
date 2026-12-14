#include "core/game/utilities/RankUpMenu.h"

#include <functional>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "core/entities/robot/Robot.h"
#include "core/entities/robot/abilities/Ability.h"
#include "core/entities/robot/abilities/AreaStrike.h"
#include "core/entities/robot/abilities/Healing.h"
#include "core/entities/robot/abilities/LongStrike.h"
#include "core/entities/robot/abilities/Teleportation.h"

void RankUpMenu::ProcessPendingRankUps(Robot& robot) {
    int rank_ups = robot.ConsumePendingRankUps();
    for (int i = 0; i < rank_ups; ++i) {
        HandleRankUp(robot);
    }
}

void RankUpMenu::TryAddNewAbilityOption(std::vector<Option>& options,
                                        Robot& robot,
                                        const std::string& ability_id,
                                        const Ability& template_ability,
                                        AbilityFactory factory) {
    const auto& current_abilities = robot.GetAbilities();
    for (const auto& ability : current_abilities) {
        if (ability->GetAbilityId() == ability_id) return;
    }

    std::string description = "New ability: " + template_ability.GetName() +
                              " [" + template_ability.GetDescription() + "]";
    options.push_back({
        std::move(description),
        [robot_ptr = &robot, factory = std::move(factory)]() {
            robot_ptr->AddAbility(factory());
        }
    });
}

void RankUpMenu::HandleRankUp(Robot& robot) {
    std::cout << "\n=== Rank Up! ===\n";
    std::cout << "Choose an upgrade:\n";

    std::vector<Option> options;

    AreaStrike area_strike_template;
    LongStrike long_strike_template;
    Healing healing_template;
    Teleportation teleportation_template;

    TryAddNewAbilityOption(options, robot, "area_strike", area_strike_template,
                           []() { return std::make_unique<AreaStrike>(); });
    TryAddNewAbilityOption(options, robot, "long_strike", long_strike_template,
                           []() { return std::make_unique<LongStrike>(); });
    TryAddNewAbilityOption(options, robot, "healing", healing_template,
                           []() { return std::make_unique<Healing>(); });
    TryAddNewAbilityOption(options, robot, "teleportation", teleportation_template,
                           []() { return std::make_unique<Teleportation>(); });

    const auto& current_abilities = robot.GetAbilities();
    for (std::size_t i = 0; i < current_abilities.size(); ++i) {
        if (!current_abilities[i]->CanUpgrade()) continue;
        options.push_back({
            "Upgrade " + current_abilities[i]->GetName() + ": " +
                current_abilities[i]->GetUpgradeDescription(),
            [&robot, i]() { robot.UpgradeAbility(i); }
        });
    }

    if (options.empty()) {
        std::cout << "No upgrades available.\n";
        return;
    }

    for (std::size_t i = 0; i < options.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << options[i].first << "\n";
    }
    std::cout << "Enter choice (1-" << options.size() << "): ";

    int choice = 0;
    while (!(std::cin >> choice) || choice < 1 || choice > static_cast<int>(options.size())) {
        std::cout << "Error: please enter a number from 1 to " << options.size() << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter choice (1-" << options.size() << "): ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    options[choice - 1].second();
    std::cout << "Upgrade applied.\n\n";
}
#include "core/game/utilities/AbilitySelector.h"

#include <iostream>
#include <limits>
#include <memory>
#include <vector>

#include "core/entities/robot/Robot.h"
#include "core/entities/robot/abilities/AreaStrike.h"
#include "core/entities/robot/abilities/Healing.h"
#include "core/entities/robot/abilities/LongStrike.h"
#include "core/entities/robot/abilities/Teleportation.h"

void AbilitySelector::ChooseInitialAbility(Robot& robot) {
    std::vector<std::unique_ptr<Ability>> available;
    available.push_back(std::make_unique<AreaStrike>());
    available.push_back(std::make_unique<LongStrike>());
    available.push_back(std::make_unique<Healing>());
    available.push_back(std::make_unique<Teleportation>());

    std::cout << "Choose your initial ability:\n";
    for (std::size_t i = 0; i < available.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << available[i]->GetName()
                  << " [" << available[i]->GetDescription() << "]\n";
    }
    std::cout << "Enter choice (1-" << available.size() << "): ";

    int choice = 0;
    while (!(std::cin >> choice) || choice < 1 ||
           choice > static_cast<int>(available.size())) {
        std::cout << "Error: please enter a number from 1 to " << available.size() << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter choice (1-" << available.size() << "): ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::size_t index = static_cast<std::size_t>(choice - 1);
    std::cout << "Ability chosen: " << available[index]->GetName() << "\n\n";
    robot.AddAbility(std::move(available[index]));
}
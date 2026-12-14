#include "core/game/utilities/AbilityUser.h"

#include <iostream>
#include <limits>

#include "core/entities/robot/Robot.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"
#include "core/geometry/Position.h"

void AbilityUser::TryUseAbility(Robot& robot, std::size_t ability_index,
                                Field& field, RobotManager& manager) {
    const auto& abilities = robot.GetAbilities();
    if (abilities.empty()) {
        std::cout << "No abilities available.\n";
        return;
    }
    if (ability_index >= abilities.size()) {
        std::cout << "Error: you don't have ability #" << (ability_index + 1) << ".\n";
        return;
    }

    const Ability& ability = *abilities[ability_index];

    if (!ability.CanUse(robot)) {
        std::cout << "Not enough energy to use " << ability.GetName() << ".\n";
        return;
    }

    Position target = robot.GetPosition();
    if (ability.RequiresTarget()) {
        std::cout << "Enter target (x y): ";
        int x = 0, y = 0;
        if (!ReadCoordinates(x, y)) {
            return;
        }
        target = Position(x - 1, y - 1);
        if (!ability.IsValidTarget(robot, target, field, manager)) {
            std::cout << "Error: invalid target for " << ability.GetName() << ".\n";
            return;
        }
    }

    if (robot.UseAbility(ability_index, target, field, manager)) {
        std::cout << "Used " << ability.GetName() << ".\n";
    } else {
        std::cout << "Failed to use ability.\n";
    }
}

bool AbilityUser::ReadCoordinates(int& x, int& y) {
    while (!(std::cin >> x >> y)) {
        std::cout << "Error: invalid coordinates. Please enter two numbers (x y).\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Enter target (x y): ";
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return true;
}
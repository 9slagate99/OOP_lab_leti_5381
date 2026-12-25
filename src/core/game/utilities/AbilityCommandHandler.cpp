#include "core/game/utilities/AbilityCommandHandler.h"
#include "core/entities/robot/Robot.h"
#include "core/geometry/Position.h"
#include "core/input/InputSystem.h"
#include "renderer/Renderer.h"

bool AbilityCommandHandler::Handle(Robot& robot, std::size_t ability_index, Field& field,
                                   RobotManager& manager, InputSystem& input_system,
                                   Renderer& renderer) const {
    AbilityUser::Result usable = ability_user_.CheckUsable(robot, ability_index);
    if (usable != AbilityUser::Result::Success) {
        renderer.PrintMessage(DescribeResult(usable, robot, ability_index));
        return false;
    }
    Position target = robot.GetPosition();
    if (ability_user_.RequiresTarget(robot, ability_index) &&
        !target_selector_.TryRead(target, input_system, renderer)) {
        return false;
    }
    AbilityUser::Result result = ability_user_.Use(robot, ability_index, target,
                                                   field, manager);
    renderer.PrintMessage(DescribeResult(result, robot, ability_index));
    return result == AbilityUser::Result::Success;
}

std::string AbilityCommandHandler::DescribeResult(AbilityUser::Result result,
                                                  const Robot& robot,
                                                  std::size_t ability_index) const {
    switch (result) {
        case AbilityUser::Result::NoAbilities:
            return "No abilities available.";
        case AbilityUser::Result::InvalidIndex:
            return "Error: you don't have ability #" + std::to_string(ability_index + 1) + ".";
        default:
            break;
    }
    std::string name = robot.GetAbilities()[ability_index]->GetName();
    switch (result) {
        case AbilityUser::Result::NotEnoughEnergy:
            return "Not enough energy to use " + name + ".";
        case AbilityUser::Result::InvalidTarget:
            return "Error: invalid target for " + name + ".";
        case AbilityUser::Result::Blocked:
            return name + " was not activated: Overload.";
        default:
            return "Used " + name + ".";
    }
}
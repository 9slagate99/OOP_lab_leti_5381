#ifndef ABILITY_COMMAND_HANDLER_H_
#define ABILITY_COMMAND_HANDLER_H_

#include <cstddef>
#include <string>
#include "core/game/utilities/AbilityUser.h"
#include "core/game/utilities/TargetSelector.h"

class Robot;
class Field;
class RobotManager;
class InputSystem;
class Renderer;

class AbilityCommandHandler {
public:
    bool Handle(Robot& robot, std::size_t ability_index, Field& field,
                RobotManager& manager, InputSystem& input_system,
                Renderer& renderer) const;

private:
    std::string DescribeResult(AbilityUser::Result result, const Robot& robot,
                               std::size_t ability_index) const;

    AbilityUser ability_user_;
    TargetSelector target_selector_;
};

#endif
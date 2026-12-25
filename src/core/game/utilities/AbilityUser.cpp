#include "core/game/utilities/AbilityUser.h"
#include "core/entities/robot/Robot.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"
#include "core/geometry/Position.h"

AbilityUser::Result AbilityUser::CheckUsable(const Robot& robot,
                                             std::size_t ability_index) const {
    const auto& abilities = robot.GetAbilities();
    if (abilities.empty()) return Result::NoAbilities;
    if (ability_index >= abilities.size()) return Result::InvalidIndex;
    if (!abilities[ability_index]->CanUse(robot)) return Result::NotEnoughEnergy;
    return Result::Success;
}

bool AbilityUser::RequiresTarget(const Robot& robot, std::size_t ability_index) const {
    return robot.GetAbilities()[ability_index]->RequiresTarget();
}

AbilityUser::Result AbilityUser::Use(Robot& robot, std::size_t ability_index,
                                     const Position& target, Field& field,
                                     RobotManager& manager) const {
    Result usable = CheckUsable(robot, ability_index);
    if (usable != Result::Success) return usable;
    const Ability& ability = *robot.GetAbilities()[ability_index];
    if (ability.RequiresTarget() &&
        !ability.IsValidTarget(robot, target, field, manager)) {
        return Result::InvalidTarget;
    }
    if (!robot.UseAbility(ability_index, target, field, manager)) {
        return Result::Blocked;
    }
    return Result::Success;
}
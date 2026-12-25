#ifndef ABILITY_USER_H_
#define ABILITY_USER_H_

#include <cstddef>

class Robot;
class Field;
class RobotManager;
class Position;

class AbilityUser {
public:
    enum class Result {
        Success,
        NoAbilities,
        InvalidIndex,
        NotEnoughEnergy,
        InvalidTarget,
        Blocked
    };

    Result CheckUsable(const Robot& robot, std::size_t ability_index) const;
    bool RequiresTarget(const Robot& robot, std::size_t ability_index) const;
    Result Use(Robot& robot, std::size_t ability_index, const Position& target,
               Field& field, RobotManager& manager) const;
};

#endif
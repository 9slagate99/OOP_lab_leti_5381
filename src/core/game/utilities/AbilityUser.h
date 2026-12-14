#ifndef ABILITY_USER_H_
#define ABILITY_USER_H_

#include <cstddef>

class Robot;
class Field;
class RobotManager;

class AbilityUser {
public:
    void TryUseAbility(Robot& robot, std::size_t ability_index,
                       Field& field, RobotManager& manager);

private:
    bool ReadCoordinates(int& x, int& y);
};

#endif
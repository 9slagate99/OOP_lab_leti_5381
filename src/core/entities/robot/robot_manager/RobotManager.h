#ifndef ROBOT_MANAGER_H_
#define ROBOT_MANAGER_H_

#include <memory>
#include <vector>

#include "core/entities/robot/Robot.h"
#include "core/entities/team/Team.h"
#include "core/geometry/Position.h"

class Field;

class RobotManager {
public:
    Robot* CreateRobot(Position position, const Stats& stats, Team team);

    std::vector<Robot*> GetAllRobots() const;
    std::vector<Robot*> GetTeam(Team team) const;
    Robot* FindRobotAt(Position position) const;

    void MoveRobot(Robot& robot, Position direction, Field& field);

private:
    static const int kMoveEnergyCost = 1;
    std::vector<std::unique_ptr<Robot>> robots_;
};

#endif
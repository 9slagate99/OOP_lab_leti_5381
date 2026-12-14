#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"

Robot* RobotManager::CreateRobot(Position position, const Stats& stats, Team team) {
    robots_.push_back(std::make_unique<Robot>(position, stats, team));
    return robots_.back().get();
}

std::vector<Robot*> RobotManager::GetAllRobots() const {
    std::vector<Robot*> result;
    result.reserve(robots_.size());
    for (const auto& robot : robots_) {
        result.push_back(robot.get());
    }
    return result;
}

std::vector<Robot*> RobotManager::GetTeam(Team team) const {
    std::vector<Robot*> result;
    for (const auto& robot : robots_) {
        if (robot->IsAlive() && robot->GetTeam() == team) {
            result.push_back(robot.get());
        }
    }
    return result;
}

Robot* RobotManager::FindRobotAt(Position position) const {
    for (const auto& robot : robots_) {
        if (robot->IsAlive() && robot->GetPosition() == position) {
            return robot.get();
        }
    }
    return nullptr;
}

void RobotManager::MoveRobot(Robot& robot, Position direction, Field& field) {
    if (!robot.IsAlive()) return;
    if (!robot.CanMove()) return;

    Position current = robot.GetPosition();
    Position next(current.GetX() + direction.GetX(), current.GetY() + direction.GetY());

    if (!field.IsValidPosition(next) || !field.IsPassable(next)) return;

    Robot* target = FindRobotAt(next);
    if (target != nullptr) {
        robot.Interact(*target);
        return;
    }

    robot.SpendEnergy(kMoveEnergyCost);
    robot.SetPosition(next);
    robot.ApplyCellStatuses(field.GetCell(next));
}
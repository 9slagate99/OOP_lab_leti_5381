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

bool RobotManager::MoveRobot(Robot& robot, Position direction, Field& field) {
    if (!robot.IsAlive() || !robot.CanMove()) return false;
    Position current = robot.GetPosition();
    Position next(current.GetX() + direction.GetX(), current.GetY() + direction.GetY());
    if (!field.IsValidPosition(next) || !field.IsPassable(next)) return false;

    Robot* target = FindRobotAt(next);
    if (target != nullptr) {
        robot.Interact(*target);
        return true;
    }

    robot.SpendEnergy(kMoveEnergyCost);
    robot.SetPosition(next);
    robot.ApplyCellStatuses(field.GetCell(next));
    return true;
}

std::unique_ptr<Robot> RobotManager::ExtractRobot(Robot* robot) {
    for (auto it = robots_.begin(); it != robots_.end(); ++it) {
        if (it->get() == robot) {
            std::unique_ptr<Robot> extracted = std::move(*it);
            robots_.erase(it);
            return extracted;
        }
    }
    return nullptr;
}

void RobotManager::AddRobot(std::unique_ptr<Robot> robot) {
    if (robot) robots_.push_back(std::move(robot));
}

void RobotManager::Clear() { robots_.clear(); }
int RobotManager::GetRobotCount() const { return robots_.size(); }
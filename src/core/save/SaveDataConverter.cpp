#include "core/save/SaveDataConverter.h"
#include "core/entities/robot/Robot.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"

SaveData SaveDataConverter::CollectSaveData(const Field& field, const RobotManager& manager,
                                            const Robot* player_robot,
                                            const std::string& strategy_type,
                                            int current_level, int total_levels,
                                            const GameSettings& settings) const {
    SaveData data;
    data.version = SaveData::kCurrentVersion;
    data.strategy_type = strategy_type;
    data.current_level = current_level;
    data.total_levels = total_levels;
    data.field_width = field.GetWidth();
    data.field_height = field.GetHeight();
    data.difficulty = settings.GetDifficultySaveValue();
    data.modifiers = settings.GetModifierSaveValues();

    for (int x = 0; x < field.GetWidth(); ++x) {
        for (int y = 0; y < field.GetHeight(); ++y) {
            data.cells.push_back(CollectCellData(field, Position(x, y)));
        }
    }

    for (Robot* robot : manager.GetAllRobots()) {
        if (!robot->IsAlive()) continue;
        if (robot == player_robot) {
            data.player_index = static_cast<int>(data.robots.size());
        }
        data.robots.push_back(CollectRobotData(*robot));
    }
    return data;
}

CellSaveData SaveDataConverter::CollectCellData(const Field& field, Position position) const {
    const Cell& cell = field.GetCell(position);
    CellSaveData cell_data;
    cell_data.x = position.GetX();
    cell_data.y = position.GetY();
    cell_data.passable = cell.IsPassable();
    cell_data.discovered = cell.IsDiscovered();
    CollectStatuses(cell.GetStatuses(), cell_data.status_ids, cell_data.status_params);
    return cell_data;
}

RobotSaveData SaveDataConverter::CollectRobotData(const Robot& robot) const {
    const Stats& stats = robot.GetStats();
    RobotSaveData robot_data;
    robot_data.team = robot.GetTeam() == Team::Player ? "Player" : "Enemy";
    robot_data.x = robot.GetPosition().GetX();
    robot_data.y = robot.GetPosition().GetY();
    robot_data.hp = stats.GetHealth();
    robot_data.max_hp = stats.GetMaxHealth();
    robot_data.atk = stats.GetAttack();
    robot_data.heal = stats.GetHeal();
    robot_data.en = stats.GetEnergy();
    robot_data.max_en = stats.GetMaxEnergy();
    robot_data.exp = stats.GetExperience();
    robot_data.needed_exp = stats.GetNeededRankExp();
    robot_data.rank = stats.GetRank();
    robot_data.sight_range = stats.GetSightRange();
    for (const auto& ability : robot.GetAbilities()) {
        robot_data.ability_ids.push_back(ability->GetAbilityId());
        robot_data.ability_params.push_back(ability->GetSaveParams());
    }
    CollectStatuses(robot.GetStatuses(), robot_data.status_ids, robot_data.status_params);
    return robot_data;
}

void SaveDataConverter::CollectStatuses(const std::vector<std::unique_ptr<Status>>& statuses,
                                        std::vector<std::string>& ids,
                                        std::vector<std::vector<int>>& params) const {
    for (const auto& status : statuses) {
        if (status->IsExpired()) continue;
        ids.push_back(status->GetStatusId());
        params.push_back(status->GetSaveParams());
    }
}

void SaveDataConverter::ApplySaveData(Field& field, RobotManager& manager,
                                      const SaveData& data, Robot*& out_player_robot) const {
    field.Reset(data.field_width, data.field_height);
    manager.Clear();

    for (const auto& cell_data : data.cells) {
        Cell& cell = field.GetCell(Position(cell_data.x, cell_data.y));
        cell.SetPassable(cell_data.passable);
        cell.SetDiscovered(cell_data.discovered);
        cell.ClearStatuses();
        for (auto& status : RestoreStatuses(cell_data.status_ids, cell_data.status_params)) {
            cell.AddStatus(std::move(status));
        }
    }

    std::vector<Robot*> restored_robots;
    for (const auto& robot_data : data.robots) {
        restored_robots.push_back(RestoreRobot(robot_data, manager));
    }

    out_player_robot = nullptr;
    if (data.player_index >= 0 &&
        data.player_index < static_cast<int>(restored_robots.size())) {
        out_player_robot = restored_robots[data.player_index];
    }
}

std::vector<std::unique_ptr<Status>> SaveDataConverter::RestoreStatuses(
    const std::vector<std::string>& ids,
    const std::vector<std::vector<int>>& params) const {
    std::vector<std::unique_ptr<Status>> statuses;
    for (std::size_t i = 0; i < ids.size(); ++i) {
        std::unique_ptr<Status> status = status_factory_.Load(ids[i], params[i]);
        if (status) statuses.push_back(std::move(status));
    }
    return statuses;
}

Robot* SaveDataConverter::RestoreRobot(const RobotSaveData& robot_data,
                                       RobotManager& manager) const {
    Stats stats(robot_data.max_hp, robot_data.atk, robot_data.heal,
                robot_data.max_en, robot_data.needed_exp, robot_data.sight_range);
    Team team = robot_data.team == "Player" ? Team::Player : Team::Enemy;
    Robot* robot = manager.CreateRobot(Position(robot_data.x, robot_data.y), stats, team);
    robot->GetStats().SetHealth(robot_data.hp);
    robot->GetStats().SetEnergy(robot_data.en);
    robot->GetStats().SetExperience(robot_data.exp);
    robot->GetStats().SetRank(robot_data.rank);
    for (std::size_t i = 0; i < robot_data.ability_ids.size(); ++i) {
        robot->AddAbility(ability_factory_.Load(robot_data.ability_ids[i],
                                                robot_data.ability_params[i]));
    }
    for (auto& status : RestoreStatuses(robot_data.status_ids, robot_data.status_params)) {
        robot->AddStatus(std::move(status));
    }
    return robot;
}
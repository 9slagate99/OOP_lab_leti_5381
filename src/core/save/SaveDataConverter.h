#ifndef SAVE_DATA_CONVERTER_H_
#define SAVE_DATA_CONVERTER_H_

#include <memory>
#include <string>
#include <vector>
#include "core/entities/robot/abilities/AbilityFactory.h"
#include "core/entities/statuses/Status.h"
#include "core/entities/statuses/StatusFactory.h"
#include "core/game/settings/GameSettings.h"
#include "core/geometry/Position.h"
#include "core/save/CellSaveData.h"
#include "core/save/RobotSaveData.h"
#include "core/save/SaveData.h"

class Field;
class RobotManager;
class Robot;

class SaveDataConverter {
public:
    SaveDataConverter() = default;
    SaveData CollectSaveData(const Field& field, const RobotManager& manager,
                             const Robot* player_robot,
                             const std::string& strategy_type,
                             int current_level, int total_levels,
                             const GameSettings& settings) const;
    void ApplySaveData(Field& field, RobotManager& manager,
                       const SaveData& data, Robot*& out_player_robot) const;

private:
    CellSaveData CollectCellData(const Field& field, Position position) const;
    RobotSaveData CollectRobotData(const Robot& robot) const;
    void CollectStatuses(const std::vector<std::unique_ptr<Status>>& statuses,
                         std::vector<std::string>& ids,
                         std::vector<std::vector<int>>& params) const;
    std::vector<std::unique_ptr<Status>> RestoreStatuses(
        const std::vector<std::string>& ids,
        const std::vector<std::vector<int>>& params) const;
    Robot* RestoreRobot(const RobotSaveData& robot_data, RobotManager& manager) const;

    AbilityFactory ability_factory_;
    StatusFactory status_factory_;
};

#endif
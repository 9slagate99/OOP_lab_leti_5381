#include "core/game/strategies/FixedLevelStrategy.h"
#include <stdexcept>
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"
#include "core/game/strategies/LevelFileLoader.h"

FixedLevelStrategy::FixedLevelStrategy(const SaveSystem& save_system,
                                       const std::string& directory)
    : has_warnings_(false) {
    LevelFileLoader loader(save_system);
    has_warnings_ = !loader.LoadLevels(directory, levels_, warning_message_);
}


Robot* FixedLevelStrategy::GenerateLevel(int level_number, Field& field,
                                         RobotManager& manager,
                                         int enemy_strength_percent) const {
    if (level_number < 1 || level_number > static_cast<int>(levels_.size())) {
        throw std::out_of_range("Level number is out of range");
    }
    SaveData level = levels_[level_number - 1];
    ResetPlayerLoadout(level);
    ApplyEnemyStrength(level, enemy_strength_percent);
    Robot* player = nullptr;
    save_converter_.ApplySaveData(field, manager, level, player);
    return player;
}

void FixedLevelStrategy::ResetPlayerLoadout(SaveData& level) const {
    RobotSaveData& player = level.robots[level.player_index];
    player.ability_ids.clear();
    player.ability_params.clear();
    player.status_ids.clear();
    player.status_params.clear();
}

void FixedLevelStrategy::ApplyEnemyStrength(SaveData& level, int percent) const {
    for (RobotSaveData& robot : level.robots) {
        if (robot.team != "Enemy" || robot.hp == 0) {
            continue;
        }
        robot.hp = strength_scaler_.Scale(robot.hp, percent);
        robot.max_hp = strength_scaler_.Scale(robot.max_hp, percent);
        robot.atk = strength_scaler_.Scale(robot.atk, percent);
        robot.heal = strength_scaler_.Scale(robot.heal, percent);
        robot.en = strength_scaler_.Scale(robot.en, percent);
        robot.max_en = strength_scaler_.Scale(robot.max_en, percent);
    }
}

bool FixedLevelStrategy::HasNextLevel(int current_level) const {
    return current_level < static_cast<int>(levels_.size());
}


bool FixedLevelStrategy::HasLevelLimit() const {
    return true;
}

int FixedLevelStrategy::GetLevelLimit() const {
    return static_cast<int>(levels_.size());
}

std::string FixedLevelStrategy::GetTypeName() const {
    return "fixed";
}

bool FixedLevelStrategy::HasWarnings() const {
    return has_warnings_;
}

std::string FixedLevelStrategy::GetWarningMessage() const {
    return warning_message_;
}
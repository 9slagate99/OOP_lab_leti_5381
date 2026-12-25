#ifndef FIXED_LEVEL_STRATEGY_H_
#define FIXED_LEVEL_STRATEGY_H_

#include <string>
#include <vector>
#include "core/generator/EnemyStrengthScaler.h"
#include "core/save/SaveData.h"
#include "core/save/SaveDataConverter.h"
#include "core/save/SaveSystem.h"

class Field;
class Robot;
class RobotManager;

class FixedLevelStrategy {
public:
    explicit FixedLevelStrategy(const SaveSystem& save_system,
                                const std::string& directory = "levels");
    Robot* GenerateLevel(int level_number, Field& field, RobotManager& manager,
                         int enemy_strength_percent) const;
    bool HasNextLevel(int current_level) const;
    bool HasLevelLimit() const;
    int GetLevelLimit() const;
    std::string GetTypeName() const;
    bool HasWarnings() const;
    std::string GetWarningMessage() const;

private:
    void ResetPlayerLoadout(SaveData& level) const;
    void ApplyEnemyStrength(SaveData& level, int percent) const;

    std::vector<SaveData> levels_;
    SaveDataConverter save_converter_;
    EnemyStrengthScaler strength_scaler_;
    bool has_warnings_;
    std::string warning_message_;
};

#endif
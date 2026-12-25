#ifndef SAVE_DATA_H_
#define SAVE_DATA_H_

#include <string>
#include <vector>
#include "core/save/CellSaveData.h"
#include "core/save/RobotSaveData.h"

struct SaveData {
    static const int kCurrentVersion = 2;

    int version;
    std::string strategy_type;
    int current_level;
    int total_levels;
    int field_width;
    int field_height;
    int difficulty;
    std::vector<int> modifiers;
    std::vector<CellSaveData> cells;
    std::vector<RobotSaveData> robots;
    int player_index;

    SaveData() : version(0), current_level(0), total_levels(0), field_width(0),
                 field_height(0), difficulty(0), player_index(-1) {}

    bool IsValid() const;
    std::string GetValidationError() const;

private:
    std::string GetCellsError() const;
    std::string GetRobotsError() const;
    std::string GetRobotError(const RobotSaveData& robot) const;
};

#endif
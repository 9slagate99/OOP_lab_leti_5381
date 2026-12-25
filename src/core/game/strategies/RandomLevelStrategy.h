#ifndef RANDOM_LEVEL_STRATEGY_H_
#define RANDOM_LEVEL_STRATEGY_H_

#include <string>
#include "core/game/strategies/GeneratedLevelBuilder.h"

class RandomLevelStrategy {
public:
    RandomLevelStrategy(int total_levels, int field_width, int field_height);
    Robot* GenerateLevel(int level_number, Field& field, RobotManager& manager,
                         int enemy_strength_percent) const;
    bool HasNextLevel(int current_level) const;
    bool HasLevelLimit() const;
    int GetLevelLimit() const;
    std::string GetTypeName() const;

private:
    GeneratedLevelBuilder builder_;
    int total_levels_;
};

#endif
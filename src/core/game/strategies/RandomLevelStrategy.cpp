#include "core/game/strategies/RandomLevelStrategy.h"
#include <stdexcept>

RandomLevelStrategy::RandomLevelStrategy(int total_levels, int field_width, int field_height)
    : builder_(field_width, field_height),
      total_levels_(total_levels) {
    if (total_levels < 1) {
        throw std::invalid_argument("Total levels must be positive");
    }
}

Robot* RandomLevelStrategy::GenerateLevel(int level_number, Field& field,
                                          RobotManager& manager,
                                          int enemy_strength_percent) const {
    return builder_.Build(level_number, field, manager, enemy_strength_percent);
}

bool RandomLevelStrategy::HasNextLevel(int current_level) const {
    return current_level < total_levels_;
}

bool RandomLevelStrategy::HasLevelLimit() const {
    return true;
}

int RandomLevelStrategy::GetLevelLimit() const {
    return total_levels_;
}

std::string RandomLevelStrategy::GetTypeName() const {
    return "random";
}
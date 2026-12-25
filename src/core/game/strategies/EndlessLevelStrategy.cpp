#include "core/game/strategies/EndlessLevelStrategy.h"
#include <stdexcept>

EndlessLevelStrategy::EndlessLevelStrategy(int field_width, int field_height)
    : builder_(field_width, field_height) {}

Robot* EndlessLevelStrategy::GenerateLevel(int level_number, Field& field,
                                           RobotManager& manager,
                                           int enemy_strength_percent) const {
    return builder_.Build(level_number, field, manager, enemy_strength_percent);
}

bool EndlessLevelStrategy::HasNextLevel(int) const {
    return true;
}

bool EndlessLevelStrategy::HasLevelLimit() const {
    return false;
}


int EndlessLevelStrategy::GetLevelLimit() const {
    throw std::logic_error("Endless game has no level limit");
}

std::string EndlessLevelStrategy::GetTypeName() const {
    return "endless";
}
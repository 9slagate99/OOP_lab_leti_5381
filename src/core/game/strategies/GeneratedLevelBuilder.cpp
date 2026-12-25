#include "core/game/strategies/GeneratedLevelBuilder.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"
#include "core/generator/Generator.h"

GeneratedLevelBuilder::GeneratedLevelBuilder(int field_width, int field_height)
    : field_width_(field_width),
      field_height_(field_height) {}

Robot* GeneratedLevelBuilder::Build(int level_number, Field& field,
                                    RobotManager& manager,
                                    int enemy_strength_percent) const {
    field.Reset(field_width_, field_height_);
    manager.Clear();
    Generator generator(field, manager, level_number, enemy_strength_percent);
    return generator.Generate();
}
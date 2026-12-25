#include "core/save/SaveEntityValidator.h"
#include "core/entities/robot/abilities/Ability.h"
#include "core/entities/statuses/Status.h"

bool SaveEntityValidator::AreEntitiesLoadable(const SaveData& data) const {
    for (const CellSaveData& cell : data.cells) {
        for (std::size_t i = 0; i < cell.status_ids.size(); ++i) {
            if (status_factory_.Load(cell.status_ids[i], cell.status_params[i]) == nullptr) {
                return false;
            }
        }
    }
    for (const RobotSaveData& robot : data.robots) {
        for (std::size_t i = 0; i < robot.ability_ids.size(); ++i) {
            if (ability_factory_.Load(robot.ability_ids[i], robot.ability_params[i]) == nullptr) {
                return false;
            }
        }
        for (std::size_t i = 0; i < robot.status_ids.size(); ++i) {
            if (status_factory_.Load(robot.status_ids[i], robot.status_params[i]) == nullptr) {
                return false;
            }
        }
    }
    return true;
}
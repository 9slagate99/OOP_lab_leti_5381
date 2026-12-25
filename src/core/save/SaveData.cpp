#include "core/save/SaveData.h"
#include <set>
#include "core/field/Field.h"
#include "core/game/settings/GameSettingsFactory.h"

bool SaveData::IsValid() const {
    return GetValidationError().empty();
}

std::string SaveData::GetValidationError() const {
    if (version != kCurrentVersion) {
        return "Unsupported save version";
    }
    if (strategy_type != "random" && strategy_type != "endless" &&
        strategy_type != "fixed") {
        return "Unknown strategy type";
    }
    if (current_level < 1) {
        return "Invalid level number";
    }
    if (field_width < Field::kMinSize || field_width > Field::kMaxSize) {
        return "Invalid field width";
    }
    if (field_height < Field::kMinSize || field_height > Field::kMaxSize) {
        return "Invalid field height";
    }
    GameSettings settings;
    if (!GameSettingsFactory().TryRestore(difficulty, modifiers, settings)) {
        return "Invalid difficulty settings";
    }
    if (strategy_type != "endless" &&
        (total_levels < 1 || current_level > total_levels)) {
        return "Invalid total levels";
    }
    if (static_cast<int>(cells.size()) != field_width * field_height) {
        return "Cell count mismatch";
    }
    std::string cells_error = GetCellsError();
    if (!cells_error.empty()) return cells_error;
    return GetRobotsError();
}

std::string SaveData::GetCellsError() const {
    for (std::size_t i = 0; i < cells.size(); ++i) {
        const CellSaveData& cell = cells[i];
        int expected_x = static_cast<int>(i) / field_height;
        int expected_y = static_cast<int>(i) % field_height;
        if (cell.x != expected_x || cell.y != expected_y) {
            return "Cell order mismatch";
        }
        if (cell.status_ids.size() != cell.status_params.size()) {
            return "Cell status data mismatch";
        }
    }
    return "";
}


std::string SaveData::GetRobotsError() const {
    if (robots.empty()) {
        return "No robots in save";
    }
    if (player_index < 0 || player_index >= static_cast<int>(robots.size())) {
        return "Invalid player index";
    }
    if (robots[player_index].team != "Player") {
        return "Player slot is not Player";
    }
    if (robots[player_index].hp <= 0) {
        return "Player robot is dead";
    }

    std::set<std::pair<int, int>> occupied_positions;
    for (const RobotSaveData& robot : robots) {
        std::string robot_error = GetRobotError(robot);
        if (!robot_error.empty()) {
            return robot_error;
        }
        if (robot.hp > 0 &&
            !occupied_positions.insert(std::make_pair(robot.x, robot.y)).second) {
            return "Two robots share one cell";
        }
    }
    return "";
}

std::string SaveData::GetRobotError(const RobotSaveData& robot) const {
    if (robot.team != "Player" && robot.team != "Enemy") return "Invalid robot team";
    if (robot.x < 0 || robot.x >= field_width) return "Robot x is out of field";
    if (robot.y < 0 || robot.y >= field_height) {
        return "Robot y is out of field";
    }
    if (!cells[robot.x * field_height + robot.y].passable) {
        return "Robot stands on impassable cell";
    }
    if (robot.max_hp <= 0 || robot.atk <= 0 || robot.heal <= 0) {
        return "Invalid robot stats";
    }
    if (robot.hp < 0 || robot.hp > robot.max_hp) return "Invalid robot health";
    if (robot.max_en <= 0) return "Invalid robot max energy";
    if (robot.en < 0 || robot.en > robot.max_en) {
        return "Invalid robot energy";
    }
    if (robot.needed_exp <= 0 || robot.exp < 0) {
        return "Invalid robot experience";
    }
    if (robot.rank < 1 || robot.sight_range < 0) return "Invalid robot rank or sight";
    if (robot.ability_ids.size() != robot.ability_params.size()) {
        return "Robot ability data mismatch";
    }
    if (robot.status_ids.size() != robot.status_params.size()) {
        return "Robot status data mismatch";
    }
    std::set<std::string> unique_abilities(robot.ability_ids.begin(), robot.ability_ids.end());
    if (unique_abilities.size() != robot.ability_ids.size()) {
        return "Duplicate robot ability";
    }
    return "";
}
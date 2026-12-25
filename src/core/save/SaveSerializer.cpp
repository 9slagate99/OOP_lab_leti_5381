#include "core/save/SaveSerializer.h"
#include <exception>
#include <istream>
#include <ostream>

const std::size_t SaveSerializer::kRobotFixedFieldCount;
const std::size_t SaveSerializer::kCellFixedFieldCount;

bool SaveSerializer::Write(std::ostream& os, const SaveData& data) const {
    return WriteHeader(os, data) && WriteCells(os, data) && WriteRobots(os, data);
}

bool SaveSerializer::Read(std::istream& is, SaveData& data, std::string& error_message) const {
    try {
        if (!ParseHeader(is, data)) {
            error_message = "Failed to parse header";
            return false;
        }
        if (!ParseCells(is, data)) {
            error_message = "Failed to parse cells";
            return false;
        }
        if (!ParseRobots(is, data)) {
            error_message = "Failed to parse robots";
            return false;
        }
    } catch (const std::exception&) {
        error_message = "Save file contains malformed numbers";
        return false;
    }
    return true;
}

bool SaveSerializer::WriteHeader(std::ostream& os, const SaveData& data) const {
    os << "version=" << data.version << "\n";
    os << "strategy_type=" << data.strategy_type << "\n";
    os << "current_level=" << data.current_level << "\n";
    os << "total_levels=" << data.total_levels << "\n";
    os << "field_width=" << data.field_width << "\n";
    os << "field_height=" << data.field_height << "\n";
    os << "difficulty=" << data.difficulty << "\n";
    os << "modifiers=" << data.modifiers.size();
    for (int modifier : data.modifiers) {
        os << "," << modifier;
    }
    os << "\n";
    return os.good();
}

bool SaveSerializer::WriteCells(std::ostream& os, const SaveData& data) const {
    os << "cell_count=" << data.cells.size() << "\n";
    for (const auto& cell : data.cells) {
        os << "cell=" << cell.x << "," << cell.y << ","
           << (cell.passable ? 1 : 0) << ","
           << (cell.discovered ? 1 : 0);
        WriteNamedParams(os, cell.status_ids, cell.status_params);
        os << "\n";
    }
    return os.good();
}

bool SaveSerializer::WriteRobots(std::ostream& os, const SaveData& data) const {
    os << "robot_count=" << data.robots.size() << "\n";
    os << "player_index=" << data.player_index << "\n";
    for (const auto& robot : data.robots) {
        os << "robot=" << robot.team << "," << robot.x << "," << robot.y << ","
           << robot.hp << "," << robot.max_hp << "," << robot.atk << ","
           << robot.heal << "," << robot.en << "," << robot.max_en << ","
           << robot.exp << "," << robot.needed_exp << "," << robot.rank << ","
           << robot.sight_range;
        WriteNamedParams(os, robot.ability_ids, robot.ability_params);
        WriteNamedParams(os, robot.status_ids, robot.status_params);
        os << "\n";
    }
    return os.good();
}

void SaveSerializer::WriteNamedParams(std::ostream& os, const std::vector<std::string>& ids,
                                      const std::vector<std::vector<int>>& params) const {
    os << "," << ids.size();
    for (std::size_t i = 0; i < ids.size(); ++i) {
        os << "," << ids[i] << "," << params[i].size();
        for (int value : params[i]) {
            os << "," << value;
        }
    }
}

bool SaveSerializer::ReadField(std::istream& is, const std::string& expected_key,
                               std::string& value) const {
    std::string line;
    while (std::getline(is, line)) {
        std::string key;
        TextParser::LineType line_type = text_parser_.ParseKeyValue(line, key, value);
        if (line_type == TextParser::LineType::Empty) continue;
        return line_type == TextParser::LineType::KeyValue && key == expected_key;
    }
    return false;
}

bool SaveSerializer::ReadIntField(std::istream& is, const std::string& expected_key,
                                  int& value) const {
    std::string text;
    if (!ReadField(is, expected_key, text)) {
        return false;
    }
    value = std::stoi(text);
    return true;
}

bool SaveSerializer::ParseHeader(std::istream& is, SaveData& data) const {
    return ReadIntField(is, "version", data.version) &&
           ReadField(is, "strategy_type", data.strategy_type) &&
           ReadIntField(is, "current_level", data.current_level) &&
           ReadIntField(is, "total_levels", data.total_levels) &&
           ReadIntField(is, "field_width", data.field_width) &&
           ReadIntField(is, "field_height", data.field_height) &&
           ReadIntField(is, "difficulty", data.difficulty) &&
           ParseModifiers(is, data);
}

bool SaveSerializer::ParseModifiers(std::istream& is, SaveData& data) const {
    std::string value;
    if (!ReadField(is, "modifiers", value)) return false;
    std::vector<std::string> parts = text_parser_.Split(value, ',');
    if (parts.empty()) {
        return false;
    }
    int count = std::stoi(parts[0]);
    if (count < 0 || count > kMaxEntriesPerObject) {
        return false;
    }
    if (parts.size() != static_cast<std::size_t>(count) + 1) return false;
    for (int i = 1; i <= count; ++i) {
        data.modifiers.push_back(std::stoi(parts[i]));
    }
    return true;
}

bool SaveSerializer::ParseNamedParams(const std::vector<std::string>& parts, std::size_t& index,
                                      std::vector<std::string>& ids,
                                      std::vector<std::vector<int>>& params) const {
    if (index >= parts.size()) return false;
    int count = std::stoi(parts[index++]);
    if (count < 0 || count > kMaxEntriesPerObject) return false;
    for (int i = 0; i < count; ++i) {
        if (index + 1 >= parts.size()) {
            return false;
        }
        ids.push_back(parts[index++]);
        int param_count = std::stoi(parts[index++]);
        if (param_count < 0 ||
            static_cast<std::size_t>(param_count) > parts.size() - index) {
            return false;
        }
        std::vector<int> values;
        for (int p = 0; p < param_count; ++p) {
            values.push_back(std::stoi(parts[index++]));
        }
        params.push_back(values);
    }
    return true;
}

bool SaveSerializer::ParseCells(std::istream& is, SaveData& data) const {
    int count = 0;
    if (!ReadIntField(is, "cell_count", count)) {
        return false;
    }
    if (count < 0 || count > kMaxObjectCount) return false;
    data.cells.resize(count);
    for (CellSaveData& cell : data.cells) {
        std::string value;
        if (!ReadField(is, "cell", value)) return false;
        std::vector<std::string> parts = text_parser_.Split(value, ',');
        if (parts.size() <= kCellFixedFieldCount) return false;
        cell.x = std::stoi(parts[0]);
        cell.y = std::stoi(parts[1]);
        cell.passable = parts[2] == "1";
        cell.discovered = parts[3] == "1";
        std::size_t index = kCellFixedFieldCount;
        if (!ParseNamedParams(parts, index, cell.status_ids, cell.status_params)) {
            return false;
        }
        if (index != parts.size()) {
            return false;
        }
    }
    return true;
}


bool SaveSerializer::ParseRobots(std::istream& is, SaveData& data) const {
    int robot_count = 0;
    if (!ReadIntField(is, "robot_count", robot_count)) {
        return false;
    }
    if (robot_count < 0 || robot_count > kMaxObjectCount) return false;
    if (!ReadIntField(is, "player_index", data.player_index)) {
        return false;
    }
    data.robots.resize(robot_count);
    for (RobotSaveData& robot : data.robots) {
        std::string value;
        if (!ReadField(is, "robot", value)) {
            return false;
        }
        std::vector<std::string> parts = text_parser_.Split(value, ',');
        if (parts.size() <= kRobotFixedFieldCount) return false;
        robot.team = parts[0];
        robot.x = std::stoi(parts[1]);
        robot.y = std::stoi(parts[2]);
        robot.hp = std::stoi(parts[3]);
        robot.max_hp = std::stoi(parts[4]);
        robot.atk = std::stoi(parts[5]);
        robot.heal = std::stoi(parts[6]);
        robot.en = std::stoi(parts[7]);
        robot.max_en = std::stoi(parts[8]);
        robot.exp = std::stoi(parts[9]);
        robot.needed_exp = std::stoi(parts[10]);
        robot.rank = std::stoi(parts[11]);
        robot.sight_range = std::stoi(parts[12]);
        std::size_t index = kRobotFixedFieldCount;
        if (!ParseNamedParams(parts, index, robot.ability_ids, robot.ability_params)) {
            return false;
        }
        if (!ParseNamedParams(parts, index, robot.status_ids, robot.status_params)) {
            return false;
        }
        if (index != parts.size()) return false;
    }
    return true;
}
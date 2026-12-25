#include "core/input/InputSystem.h"
#include <exception>
#include <istream>
#include <sstream>

InputSystem::InputSystem(const InputConfig& config, std::istream& input)
    : config_(config), input_(input), text_parser_() {}

Command InputSystem::ReadCommand() const {
    std::string line;
    if (!ReadRawLine(line)) {
        return Command(CommandType::Quit);
    }
    if (line.size() != 1) {
        return Command();
    }
    return config_.GetCommand(line[0]);
}

ReadStatus InputSystem::ReadInt(int min_value, int max_value, int& value) const {
    std::string line;
    if (!ReadRawLine(line)) return ReadStatus::EndOfInput;
    std::string text = text_parser_.Trim(line);
    try {
        std::size_t parsed_length = 0;
        int parsed_value = std::stoi(text, &parsed_length);
        if (parsed_length != text.size()) return ReadStatus::Invalid;
        if (parsed_value < min_value || parsed_value > max_value) return ReadStatus::Invalid;
        value = parsed_value;
        return ReadStatus::Success;
    } catch (const std::exception&) {
        return ReadStatus::Invalid;
    }
}

ReadStatus InputSystem::ReadLine(std::string& line) const {
    std::string raw_line;
    if (!ReadRawLine(raw_line)) {
        return ReadStatus::EndOfInput;
    }
    line = text_parser_.Trim(raw_line);
    return ReadStatus::Success;
}

ReadStatus InputSystem::ReadCoordinates(int& x, int& y) const {
    std::string line;
    if (!ReadRawLine(line)) {
        return ReadStatus::EndOfInput;
    }
    std::istringstream stream(line);
    int parsed_x = 0;
    int parsed_y = 0;
    std::string extra;
    if (!(stream >> parsed_x >> parsed_y) || (stream >> extra)) {
        return ReadStatus::Invalid;
    }
    x = parsed_x;
    y = parsed_y;
    return ReadStatus::Success;
}

const InputConfig& InputSystem::GetConfig() const { return config_; }

bool InputSystem::ReadRawLine(std::string& line) const {
    if (!std::getline(input_, line)) {
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return true;
}
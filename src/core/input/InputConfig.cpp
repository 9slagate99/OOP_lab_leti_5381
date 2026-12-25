#include "core/input/InputConfig.h"
#include <fstream>
#include <stdexcept>
#include <vector>
#include "core/text/TextParser.h"

const std::size_t InputConfig::kMaxAbilitySlots;

InputConfig::InputConfig(std::size_t ability_slot_count)
    : ability_slot_count_(ability_slot_count),
      has_warnings_(false) {
    InitializeDefaults();
}

InputConfig::InputConfig(const std::string& filename, std::size_t ability_slot_count)
    : ability_slot_count_(ability_slot_count), has_warnings_(false) {
    if (!std::ifstream(filename).is_open()) {
        InitializeDefaults();
    } else if (!ParseFile(filename)) {
        has_warnings_ = true;
        warning_message_ = "Could not load controls file (" + warning_message_ +
                           "). Using defaults.";
        InitializeDefaults();
    } else if (!Validate()) {
        has_warnings_ = true;
        warning_message_ = "Controls file is invalid (" + warning_message_ +
                           "). Using defaults.";
        InitializeDefaults();
    }
}


InputConfig InputConfig::CreateDefault(std::size_t ability_slot_count) {
    return InputConfig(ability_slot_count);
}

InputConfig InputConfig::LoadFromFile(const std::string& filename,
                                      std::size_t ability_slot_count) {
    return InputConfig(filename, ability_slot_count);
}

Command InputConfig::GetCommand(char key) const {
    auto it = key_to_command_.find(key);
    if (it != key_to_command_.end()) {
        return it->second;
    }
    return Command();
}

char InputConfig::GetKey(const Command& command) const {
    auto it = command_to_key_.find(command);
    if (it != command_to_key_.end()) {
        return it->second;
    }
    return '\0';
}


bool InputConfig::HasWarnings() const { return has_warnings_; }
std::string InputConfig::GetWarningMessage() const { return warning_message_; }

void InputConfig::InitializeDefaults() {
    if (ability_slot_count_ > kMaxAbilitySlots) {
        throw std::invalid_argument("Too many ability slots for default keys");
    }
    key_to_command_.clear();
    command_to_key_.clear();

    key_to_command_['w'] = Command(CommandType::MoveUp);
    key_to_command_['s'] = Command(CommandType::MoveDown);
    key_to_command_['a'] = Command(CommandType::MoveLeft);
    key_to_command_['d'] = Command(CommandType::MoveRight);
    key_to_command_['e'] = Command(CommandType::EndTurn);
    key_to_command_['r'] = Command(CommandType::CycleDisplay);
    key_to_command_['q'] = Command(CommandType::Quit);
    key_to_command_['p'] = Command(CommandType::SaveGame);
    key_to_command_['l'] = Command(CommandType::LoadGame);
    for (std::size_t i = 0; i < ability_slot_count_; ++i) {
        key_to_command_[static_cast<char>('1' + i)] = Command(CommandType::UseAbility, i);
    }

    for (const auto& pair : key_to_command_) {
        command_to_key_[pair.second] = pair.first;
    }
}

bool InputConfig::Validate() {
    std::vector<Command> required_commands = {
        Command(CommandType::MoveUp), Command(CommandType::MoveDown),
        Command(CommandType::MoveLeft), Command(CommandType::MoveRight),
        Command(CommandType::EndTurn), Command(CommandType::CycleDisplay),
        Command(CommandType::Quit), Command(CommandType::SaveGame),
        Command(CommandType::LoadGame)
    };
    for (std::size_t i = 0; i < ability_slot_count_; ++i) {
        required_commands.push_back(Command(CommandType::UseAbility, i));
    }
    for (const Command& command : required_commands) {
        if (command_to_key_.find(command) == command_to_key_.end()) {
            warning_message_ = "Not all commands are assigned a key.";
            return false;
        }
    }
    if (key_to_command_.size() != command_to_key_.size()) {
        warning_message_ = "One key is assigned to multiple commands.";
        return false;
    }
    return true;
}

bool InputConfig::ParseFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        warning_message_ = "cannot open '" + filename + "'";
        return false;
    }

    TextParser parser;
    std::map<char, Command> temp_key_to_command;
    std::map<Command, char> temp_command_to_key;

    std::string line;
    while (std::getline(file, line)) {
        std::string command_name;
        std::string key_text;
        TextParser::LineType line_type = parser.ParseKeyValue(line, command_name, key_text);
        if (line_type == TextParser::LineType::Empty) {
            continue;
        }
        if (line_type == TextParser::LineType::Invalid) {
            warning_message_ = "Invalid line format: " + parser.Trim(line);
            return false;
        }
        if (key_text.size() != 1) {
            warning_message_ = "Key must be exactly one character for command: " + command_name;
            return false;
        }

        char key = key_text[0];
        Command command = ParseCommandName(command_name);
        if (command.GetType() == CommandType::Invalid) {
            warning_message_ = "Unknown command: " + command_name;
            return false;
        }
        if (temp_key_to_command.find(key) != temp_key_to_command.end()) {
            warning_message_ = "Key assigned to multiple commands.";
            return false;
        }
        if (temp_command_to_key.find(command) != temp_command_to_key.end()) {
            warning_message_ = "Command assigned multiple keys.";
            return false;
        }
        temp_key_to_command[key] = command;
        temp_command_to_key[command] = key;
    }

    key_to_command_ = std::move(temp_key_to_command);
    command_to_key_ = std::move(temp_command_to_key);
    return true;
}


Command InputConfig::ParseCommandName(const std::string& name) const {
    if (name == "move_up") {
        return Command(CommandType::MoveUp);
    }
    if (name == "move_down") {
        return Command(CommandType::MoveDown);
    }
    if (name == "move_left") {
        return Command(CommandType::MoveLeft);
    }
    if (name == "move_right") return Command(CommandType::MoveRight);
    if (name == "end_turn") {
        return Command(CommandType::EndTurn);
    }
    if (name == "cycle_display") return Command(CommandType::CycleDisplay);
    if (name == "quit") {
        return Command(CommandType::Quit);
    }
    if (name == "save_game") {
        return Command(CommandType::SaveGame);
    }
    if (name == "load_game") {
        return Command(CommandType::LoadGame);
    }
    return ParseAbilityName(name);
}

Command InputConfig::ParseAbilityName(const std::string& name) const {
    const std::string prefix = "ability_";
    if (name.compare(0, prefix.size(), prefix) != 0) return Command();
    std::string number_text = name.substr(prefix.size());
    try {
        std::size_t parsed_length = 0;
        int slot = std::stoi(number_text, &parsed_length);
        if (parsed_length != number_text.size()) return Command();
        if (slot < 1 || static_cast<std::size_t>(slot) > ability_slot_count_) {
            return Command();
        }
        return Command(CommandType::UseAbility, static_cast<std::size_t>(slot - 1));
    } catch (const std::exception&) {
        return Command();
    }
}
#ifndef INPUT_CONFIG_H_
#define INPUT_CONFIG_H_

#include <cstddef>
#include <map>
#include <string>
#include "core/input/Command.h"

class InputConfig {
public:
    static const std::size_t kMaxAbilitySlots = 9;

    explicit InputConfig(std::size_t ability_slot_count);
    InputConfig(const std::string& filename, std::size_t ability_slot_count);

    static InputConfig CreateDefault(std::size_t ability_slot_count);
    static InputConfig LoadFromFile(const std::string& filename,
                                    std::size_t ability_slot_count);

    Command GetCommand(char key) const;
    char GetKey(const Command& command) const;
    bool HasWarnings() const;
    std::string GetWarningMessage() const;

private:
    void InitializeDefaults();
    bool Validate();
    bool ParseFile(const std::string& filename);
    Command ParseCommandName(const std::string& name) const;
    Command ParseAbilityName(const std::string& name) const;

    std::map<char, Command> key_to_command_;
    std::map<Command, char> command_to_key_;
    std::size_t ability_slot_count_;
    bool has_warnings_;
    std::string warning_message_;
};

#endif
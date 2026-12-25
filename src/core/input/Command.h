#ifndef COMMAND_H_
#define COMMAND_H_

#include <cstddef>
#include "core/input/CommandType.h"

class Command {
public:
    Command() : type_(CommandType::Invalid), ability_index_(0) {}
    explicit Command(CommandType type, std::size_t ability_index = 0)
        : type_(type),
          ability_index_(ability_index) {}

    CommandType GetType() const { return type_; }
    std::size_t GetAbilityIndex() const { return ability_index_; }

    bool operator==(const Command& other) const {
        return type_ == other.type_ && ability_index_ == other.ability_index_;
    }

    bool operator!=(const Command& other) const {
        return !(*this == other);
    }

    bool operator<(const Command& other) const {
        if (type_ != other.type_) {
            return type_ < other.type_;
        }
        return ability_index_ < other.ability_index_;
    }

private:
    CommandType type_;
    std::size_t ability_index_;
};

#endif
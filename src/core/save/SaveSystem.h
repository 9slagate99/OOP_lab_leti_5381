#ifndef SAVE_SYSTEM_H_
#define SAVE_SYSTEM_H_

#include <string>
#include "core/save/SaveData.h"
#include "core/save/SaveEntityValidator.h"
#include "core/save/SaveSerializer.h"

class SaveSystem {
public:
    SaveSystem() = default;
    bool Save(const SaveData& data, const std::string& filename) const;
    bool Load(SaveData& out_data, const std::string& filename,
              std::string& error_message) const;

private:
    SaveSerializer serializer_;
    SaveEntityValidator entity_validator_;
};

#endif
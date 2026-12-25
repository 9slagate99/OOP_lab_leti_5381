#include "core/save/SaveSystem.h"
#include <fstream>

bool SaveSystem::Save(const SaveData& data, const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) return false;
    if (!serializer_.Write(file, data)) {
        return false;
    }
    return file.good();
}

bool SaveSystem::Load(SaveData& out_data, const std::string& filename,
                      std::string& error_message) const {
    std::ifstream file(filename);
    if (!file.is_open()) {
        error_message = "Cannot open save file";
        return false;
    }
    SaveData loaded;
    if (!serializer_.Read(file, loaded, error_message)) {
        return false;
    }
    std::string validation_error = loaded.GetValidationError();
    if (!validation_error.empty()) {
        error_message = validation_error;
        return false;
    }
    if (!entity_validator_.AreEntitiesLoadable(loaded)) {
        error_message = "Save file contains unknown or malformed abilities or statuses";
        return false;
    }
    out_data = loaded;
    return true;
}
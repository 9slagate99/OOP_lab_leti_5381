#include "core/game/strategies/LevelFileLoader.h"
#include <fstream>

LevelFileLoader::LevelFileLoader(const SaveSystem& save_system)
    : save_system_(save_system) {}

bool LevelFileLoader::LoadLevels(const std::string& directory,
                                 std::vector<SaveData>& out_levels,
                                 std::string& error_message) const {
    std::vector<SaveData> loaded_levels;
    std::string path = BuildLevelPath(directory, 1);
    while (std::ifstream(path).is_open()) {
        SaveData level;
        std::string load_error;
        if (!save_system_.Load(level, path, load_error)) {
            error_message = "Invalid level file '" + path + "': " + load_error;
            return false;
        }
        loaded_levels.push_back(level);
        path = BuildLevelPath(directory, loaded_levels.size() + 1);
    }
    if (loaded_levels.empty()) {
        error_message = "Level file '" + path + "' not found";
        return false;
    }
    out_levels = loaded_levels;
    return true;
}

std::string LevelFileLoader::BuildLevelPath(const std::string& directory,
                                            std::size_t level_number) const {
    return directory + "/level_" + std::to_string(level_number) + ".sav";
}
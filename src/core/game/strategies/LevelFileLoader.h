#ifndef LEVEL_FILE_LOADER_H_
#define LEVEL_FILE_LOADER_H_

#include <cstddef>
#include <string>
#include <vector>
#include "core/save/SaveData.h"
#include "core/save/SaveSystem.h"

class LevelFileLoader {
public:
    explicit LevelFileLoader(const SaveSystem& save_system);
    bool LoadLevels(const std::string& directory, std::vector<SaveData>& out_levels,
                    std::string& error_message) const;

private:
    std::string BuildLevelPath(const std::string& directory, std::size_t level_number) const;

    const SaveSystem& save_system_;
};

#endif
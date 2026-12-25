#ifndef CELL_SAVE_DATA_H_
#define CELL_SAVE_DATA_H_

#include <string>
#include <vector>

struct CellSaveData {
    int x = 0;
    int y = 0;
    bool passable = true;
    bool discovered = false;
    std::vector<std::string> status_ids;
    std::vector<std::vector<int>> status_params;
};

#endif
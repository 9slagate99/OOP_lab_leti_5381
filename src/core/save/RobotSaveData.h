#ifndef ROBOT_SAVE_DATA_H_
#define ROBOT_SAVE_DATA_H_

#include <string>
#include <vector>

struct RobotSaveData {
    std::string team;
    int x = 0;
    int y = 0;
    int hp = 0;
    int max_hp = 0;
    int atk = 0;
    int heal = 0;
    int en = 0;
    int max_en = 0;
    int exp = 0;
    int needed_exp = 0;
    int rank = 0;
    int sight_range = 0;
    std::vector<std::string> ability_ids;
    std::vector<std::vector<int>> ability_params;
    std::vector<std::string> status_ids;
    std::vector<std::vector<int>> status_params;
};

#endif
#ifndef GENERATOR_CONFIG_H_
#define GENERATOR_CONFIG_H_

struct GeneratorConfig {
    int enemy_count = 3;
    int ally_count = 3;
    int impassable_count = 5;
    int single_status_chance_percent = 25;
    int double_status_chance_percent = 5;
    int player_max_hp = 100;
    int player_atk = 20;
    int player_heal = 15;
    int player_max_en = 50;
    int player_needed_rank_exp = 100;
    int player_sight_range = 2;
    int enemy_max_hp = 80;
    int enemy_atk = 15;
    int enemy_heal = 10;
    int enemy_max_en = 40;
    int enemy_needed_rank_exp = 100;
    int enemy_sight_range = 2;
    int enemy_rank = 1;
    int ally_max_hp = 80;
    int ally_atk = 15;
    int ally_heal = 10;
    int ally_max_en = 40;
    int ally_needed_rank_exp = 100;
    int ally_sight_range = 2;
};

#endif
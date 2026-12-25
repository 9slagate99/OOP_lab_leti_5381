#include "core/generator/Generator.h"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>
#include <vector>
#include "core/entities/robot/Robot.h"
#include "core/entities/robot/abilities/Healing.h"
#include "core/entities/robot/abilities/Teleportation.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"

Generator::Generator(Field& field, RobotManager& manager, int difficulty,
                     int enemy_strength_percent)
    : field_(field), manager_(manager) {
    config_.enemy_count = 3 + difficulty;
    config_.ally_count = 3;
    config_.impassable_count = 5 + difficulty;
    config_.enemy_max_hp = 80 + difficulty * 10;
    config_.enemy_atk = 15 + difficulty * 2;
    config_.enemy_heal = 10 + difficulty;
    config_.enemy_max_en = 40 + difficulty * 5;
    config_.enemy_rank = difficulty;

    int single_chance = kBaseSingleStatusChance + kSingleStatusChanceStep * (difficulty - 1);
    if (single_chance > kMaxSingleStatusChance) single_chance = kMaxSingleStatusChance;
    int double_chance = kBaseDoubleStatusChance + kDoubleStatusChanceStep * (difficulty - 1);
    if (double_chance > kMaxDoubleStatusChance) double_chance = kMaxDoubleStatusChance;
    config_.single_status_chance_percent = single_chance;
    config_.double_status_chance_percent = double_chance;
    ApplyEnemyStrength(enemy_strength_percent);
}

Generator::Generator(Field& field, RobotManager& manager, const GeneratorConfig& config,
                     int enemy_strength_percent)
    : field_(field), manager_(manager), config_(config) {
    ApplyEnemyStrength(enemy_strength_percent);
}

void Generator::ApplyEnemyStrength(int percent) {
    config_.enemy_max_hp = strength_scaler_.Scale(config_.enemy_max_hp, percent);
    config_.enemy_atk = strength_scaler_.Scale(config_.enemy_atk, percent);
    config_.enemy_heal = strength_scaler_.Scale(config_.enemy_heal, percent);
    config_.enemy_max_en = strength_scaler_.Scale(config_.enemy_max_en, percent);
}

Robot* Generator::Generate() {
    GenerateImpassableCells();
    GenerateCellStatuses();
    Robot* player = InitializeRobots();
    AssignEnemyAbilities();
    return player;
}

int Generator::GetImpassableCellLimit() const {
    int total_cells = field_.GetWidth() * field_.GetHeight();
    int required_free_cells = 1 + config_.enemy_count + config_.ally_count;
    int limit = std::min(config_.impassable_count, total_cells - required_free_cells);
    return std::max(0, limit);
}

void Generator::GenerateImpassableCells() {
    int limit = GetImpassableCellLimit();
    int placed = 0;
    while (placed < limit) {
        int x = std::rand() % field_.GetWidth();
        int y = std::rand() % field_.GetHeight();
        Position pos(x, y);
        if (field_.IsPassable(pos)) {
            field_.SetImpassable(pos);
            ++placed;
        }
    }
}

void Generator::GenerateCellStatuses() {
    for (int x = 0; x < field_.GetWidth(); ++x) {
        for (int y = 0; y < field_.GetHeight(); ++y) {
            Position pos(x, y);
            if (!field_.IsPassable(pos)) continue;

            int roll = std::rand() % 100;
            int status_count = 0;
            if (roll < config_.double_status_chance_percent) {
                status_count = 2;
            } else if (roll < config_.double_status_chance_percent +
                                  config_.single_status_chance_percent) {
                status_count = 1;
            }

            Cell& cell = field_.GetCell(pos);
            for (int i = 0; i < status_count; ++i) {
                cell.AddStatus(status_factory_.CreateRandom());
            }
        }
    }
}

void Generator::SpawnRobots(Team team, int count, const Stats& stats, int rank) {
    for (int i = 0; i < count; ++i) {
        Position pos = GetRandomEmptyPassablePosition();
        if (pos == Position(-1, -1)) {
            break;
        }
        Robot* robot = manager_.CreateRobot(pos, stats, team);
        robot->GetStats().SetRank(rank);
    }
}

Robot* Generator::InitializeRobots() {
    Position player_position = GetRandomEmptyPassablePosition();
    if (player_position == Position(-1, -1)) {
        throw std::runtime_error("Unable to place the player robot");
    }

    Stats player_stats(config_.player_max_hp, config_.player_atk, config_.player_heal,
                       config_.player_max_en, config_.player_needed_rank_exp,
                       config_.player_sight_range);
    Robot* player = manager_.CreateRobot(player_position, player_stats, Team::Player);

    Stats enemy_stats(config_.enemy_max_hp, config_.enemy_atk, config_.enemy_heal,
                      config_.enemy_max_en, config_.enemy_needed_rank_exp,
                      config_.enemy_sight_range);
    SpawnRobots(Team::Enemy, config_.enemy_count, enemy_stats, config_.enemy_rank);

    Stats ally_stats(config_.ally_max_hp, config_.ally_atk, config_.ally_heal,
                     config_.ally_max_en, config_.ally_needed_rank_exp,
                     config_.ally_sight_range);
    SpawnRobots(Team::Player, config_.ally_count, ally_stats, 1);
    return player;
}

void Generator::AssignEnemyAbilities() {
    std::vector<Robot*> enemies = manager_.GetTeam(Team::Enemy);
    for (Robot* enemy : enemies) {
        GiveRandomEnemyAbility(*enemy);
    }
}

void Generator::GiveRandomEnemyAbility(Robot& robot) {
    std::unique_ptr<Ability> ability;
    if (std::rand() % 2 == 0) {
        ability = std::make_unique<Healing>();
    } else {
        ability = std::make_unique<Teleportation>();
    }
    robot.AddAbility(std::move(ability));
}

Position Generator::GetRandomEmptyPassablePosition() const {
    std::vector<Position> available_positions;

    for (int x = 0; x < field_.GetWidth(); ++x) {
        for (int y = 0; y < field_.GetHeight(); ++y) {
            Position pos(x, y);
            if (field_.IsPassable(pos) && manager_.FindRobotAt(pos) == nullptr) {
                available_positions.push_back(pos);
            }
        }
    }

    if (available_positions.empty()) {
        return Position(-1, -1);
    }

    return available_positions[std::rand() % available_positions.size()];
}
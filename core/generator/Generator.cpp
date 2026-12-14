#include "core/generator/Generator.h"

#include <cstdlib>
#include <ctime>
#include <stdexcept>

#include "core/entities/robot/abilities/Healing.h"
#include "core/entities/robot/abilities/Teleportation.h"
#include "core/entities/statuses/Burning.h"
#include "core/entities/statuses/Overload.h"
#include "core/entities/statuses/Shield.h"
#include "core/entities/statuses/Slowdown.h"

Generator::Generator(int width, int height)
    : field_(width, height), player_robot_(nullptr) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

void Generator::GenerateImpassableCells() {
    int placed = 0;
    while (placed < kDefaultImpassableCells) {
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
            if (roll < 70) {
                status_count = 0;
            } else if (roll < 95) {
                status_count = 1;
            } else {
                status_count = 2;
            }

            Cell& cell = field_.GetCell(pos);
            for (int i = 0; i < status_count; ++i) {
                cell.AddStatus(CreateRandomStatus());
            }
        }
    }
}

std::unique_ptr<Status> Generator::CreateRandomStatus() {
    int type = std::rand() % 4;
    switch (type) {
        case 0: return std::make_unique<Slowdown>();
        case 1: return std::make_unique<Overload>();
        case 2: return std::make_unique<Burning>(3);
        case 3: return std::make_unique<Shield>(20);
        default: return nullptr;
    }
}

void Generator::SpawnRobots(Team team, int count, const Stats& stats) {
    for (int i = 0; i < count; ++i) {
        Position pos = GetRandomEmptyPassablePosition();
        if (pos == Position(-1, -1)) {
            break;
        }
        robot_manager_.CreateRobot(pos, stats, team);
    }
}

void Generator::InitializeRobots() {
    Position player_position = GetRandomEmptyPassablePosition();
    if (player_position == Position(-1, -1)) {
        throw std::runtime_error("Unable to place the player robot");
    }

    Stats player_stats(kPlayerMaxHp, kPlayerAtk, kPlayerHeal, kPlayerMaxEn,
                       kPlayerNeededRankExp, kPlayerSightRange);
    player_robot_ = robot_manager_.CreateRobot(player_position, player_stats, Team::Player);

    Stats enemy_stats(kEnemyMaxHp, kEnemyAtk, kEnemyHeal, kEnemyMaxEn,
                      kEnemyNeededRankExp, kEnemySightRange);
    SpawnRobots(Team::Enemy, kEnemyCount, enemy_stats);

    Stats ally_stats(kAllyMaxHp, kAllyAtk, kAllyHeal, kAllyMaxEn,
                     kAllyNeededRankExp, kAllySightRange);
    SpawnRobots(Team::Player, kAllyCount, ally_stats);
}

void Generator::AssignEnemyAbilities() {
    std::vector<Robot*> enemies = robot_manager_.GetTeam(Team::Enemy);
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

Field& Generator::GetField() { return field_; }
const Field& Generator::GetField() const { return field_; }

RobotManager& Generator::GetRobotManager() { return robot_manager_; }
const RobotManager& Generator::GetRobotManager() const { return robot_manager_; }

Robot* Generator::GetPlayerRobot() { return player_robot_; }
const Robot* Generator::GetPlayerRobot() const { return player_robot_; }

Position Generator::GetRandomEmptyPassablePosition() const {
    std::vector<Position> available_positions;

    for (int x = 0; x < field_.GetWidth(); ++x) {
        for (int y = 0; y < field_.GetHeight(); ++y) {
            Position pos(x, y);
            if (field_.IsPassable(pos) && robot_manager_.FindRobotAt(pos) == nullptr) {
                available_positions.push_back(pos);
            }
        }
    }

    if (available_positions.empty()) {
        return Position(-1, -1);
    }

    return available_positions[std::rand() % available_positions.size()];
}
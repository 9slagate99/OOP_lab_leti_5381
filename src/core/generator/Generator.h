#ifndef GENERATOR_H_
#define GENERATOR_H_

#include <memory>
#include "core/entities/statuses/StatusFactory.h"
#include "core/entities/team/Team.h"
#include "core/generator/EnemyStrengthScaler.h"
#include "core/generator/GeneratorConfig.h"
#include "core/geometry/Position.h"

class Field;
class RobotManager;
class Robot;
class Stats;
class Status;

class Generator {
public:
    Generator(Field& field, RobotManager& manager, int difficulty,
              int enemy_strength_percent);
    Generator(Field& field, RobotManager& manager, const GeneratorConfig& config,
              int enemy_strength_percent);

    Robot* Generate();

private:
    static const int kBaseSingleStatusChance = 25;
    static const int kSingleStatusChanceStep = 5;
    static const int kMaxSingleStatusChance = 60;
    static const int kBaseDoubleStatusChance = 5;
    static const int kDoubleStatusChanceStep = 2;
    static const int kMaxDoubleStatusChance = 30;

    void GenerateImpassableCells();
    void GenerateCellStatuses();
    Robot* InitializeRobots();
    void AssignEnemyAbilities();
    int GetImpassableCellLimit() const;
    Position GetRandomEmptyPassablePosition() const;
    void GiveRandomEnemyAbility(Robot& robot);
    void SpawnRobots(Team team, int count, const Stats& stats, int rank);
    void ApplyEnemyStrength(int percent);

    Field& field_;
    RobotManager& manager_;
    GeneratorConfig config_;
    StatusFactory status_factory_;
    EnemyStrengthScaler strength_scaler_;
};

#endif
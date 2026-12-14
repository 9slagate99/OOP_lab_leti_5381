#ifndef GENERATOR_H_
#define GENERATOR_H_

#include "core/field/Field.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/entities/stats/Stats.h"
#include "core/entities/statuses/Status.h"

class Generator {
public:
    Generator(int width, int height);

    void GenerateImpassableCells();
    void GenerateCellStatuses();
    void InitializeRobots();
    void AssignEnemyAbilities();

    Field& GetField();
    const Field& GetField() const;

    RobotManager& GetRobotManager();
    const RobotManager& GetRobotManager() const;

    Robot* GetPlayerRobot();
    const Robot* GetPlayerRobot() const;

private:
    Position GetRandomEmptyPassablePosition() const;
    void GiveRandomEnemyAbility(Robot& robot);
    void SpawnRobots(Team team, int count, const Stats& stats);
    std::unique_ptr<Status> CreateRandomStatus();

    const int kEnemyCount = 3;
    const int kAllyCount = 3;
    const int kDefaultImpassableCells = 5;

    const int kPlayerMaxHp = 100;
    const int kPlayerAtk = 20;
    const int kPlayerHeal = 15;
    const int kPlayerMaxEn = 50;
    const int kPlayerNeededRankExp = 100;
    const int kPlayerSightRange = 2;

    const int kEnemyMaxHp = 80;
    const int kEnemyAtk = 15;
    const int kEnemyHeal = 10;
    const int kEnemyMaxEn = 40;
    const int kEnemyNeededRankExp = 100;
    const int kEnemySightRange = 2;

    const int kAllyMaxHp = 80;
    const int kAllyAtk = 15;
    const int kAllyHeal = 10;
    const int kAllyMaxEn = 40;
    const int kAllyNeededRankExp = 100;
    const int kAllySightRange = 2;

    Field field_;
    RobotManager robot_manager_;
    Robot* player_robot_;
};

#endif
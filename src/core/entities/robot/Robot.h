#ifndef ROBOT_H_
#define ROBOT_H_

#include <memory>
#include <vector>

#include "core/entities/robot/abilities/Ability.h"
#include "core/entities/statuses/Status.h"
#include "core/entities/stats/Stats.h"
#include "core/entities/team/Team.h"
#include "core/geometry/Position.h"

class Field;
class RobotManager;
class Cell;

class Robot {
public:
    Robot(Position position, const Stats& stats, Team team);

    Position GetPosition() const { return position_; }
    void SetPosition(Position position) { position_ = position; }

    Team GetTeam() const { return team_; }
    const Stats& GetStats() const { return stats_; }
    Stats& GetStats() { return stats_; }
    bool IsAlive() const { return stats_.IsAlive(); }

    void TakeDamage(int damage);
    void TakeDamageFrom(int damage, Robot* attacker);
    int Heal(int amount) { return stats_.HealAlly(amount); }
    void SpendEnergy(int amount) { stats_.SpendEnergy(amount); }
    void RestoreEnergy(int amount) { stats_.RestoreEnergy(amount); }
    int GainExperience(int amount);
    int ConsumePendingRankUps();

    bool IsEnemyWith(const Robot& target) const;
    bool IsFriendlyWith(const Robot& target) const;

    void Interact(Robot& other);
    void OnTurnEnd();

    void AddAbility(std::unique_ptr<Ability> ability);
    const std::vector<std::unique_ptr<Ability>>& GetAbilities() const;
    bool UseAbility(std::size_t index, const Position& target,
                    const Field& field, RobotManager& manager);
    bool UpgradeAbility(std::size_t index);

    void AddStatus(std::unique_ptr<Status> status);
    void ProcessStatusesOnTurnEnd();
    bool CanMove() const;
    bool CanUseAbility() const;
    void ConsumeOverloads();
    void ApplyCellStatuses(Cell& cell);
    const std::vector<std::unique_ptr<Status>>& GetStatuses() const;
    int GetTotalShieldValue() const;

    void RestoreFullEnergy();
    void ClearStatuses();

private:
    static const int kEnergyRestorePerTurn = 5;

    void Attack(Robot& target);
    void HealAlly(Robot& target);
    void RemoveExpiredStatuses();

    Position position_;
    Stats stats_;
    Team team_;
    std::vector<std::unique_ptr<Ability>> abilities_;
    std::vector<std::unique_ptr<Status>> statuses_;
    int pending_rank_ups_;
};

#endif
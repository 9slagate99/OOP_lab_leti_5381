#include "core/entities/robot/Robot.h"

#include <algorithm>

#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/entities/statuses/Overload.h"
#include "core/entities/statuses/Shield.h"
#include "core/field/Cell/Cell.h"
#include "core/field/Field.h"

Robot::Robot(Position position, const Stats& stats, Team team)
    : position_(position),
      stats_(stats),
      team_(team),
      pending_rank_ups_(0) {}

bool Robot::IsEnemyWith(const Robot& target) const {
    return team_ != target.team_;
}

bool Robot::IsFriendlyWith(const Robot& target) const {
    return team_ == target.team_;
}

void Robot::Interact(Robot& other) {
    if (&other == this || !IsAlive() || !other.IsAlive()) {
        return;
    }
    if (IsEnemyWith(other)) {
        Attack(other);
    } else {
        HealAlly(other);
    }
}

void Robot::Attack(Robot& target) {
    target.TakeDamageFrom(stats_.GetAttack(), this);
}

void Robot::HealAlly(Robot& target) {
    target.Heal(stats_.GetHeal());
}

void Robot::TakeDamage(int damage) {
    int remaining_damage = damage;
    for (auto& status : statuses_) {
        remaining_damage = status->ProcessIncomingDamage(remaining_damage);
        if (remaining_damage <= 0) break;
    }
    if (remaining_damage > 0) {
        stats_.TakeDamage(remaining_damage);
    }
}

void Robot::TakeDamageFrom(int damage, Robot* attacker) {
    TakeDamage(damage);
    if (!IsAlive() && attacker != nullptr) {
        attacker->GainExperience(GetStats().GetExperienceReward());
    }
}

void Robot::OnTurnEnd() {
    RestoreEnergy(kEnergyRestorePerTurn);
    ProcessStatusesOnTurnEnd();
}

void Robot::AddAbility(std::unique_ptr<Ability> ability) {
    if (ability) {
        abilities_.push_back(std::move(ability));
    }
}

const std::vector<std::unique_ptr<Ability>>& Robot::GetAbilities() const {
    return abilities_;
}

bool Robot::UseAbility(std::size_t index, const Position& target,
                       const Field& field, RobotManager& manager) {
    if (index >= abilities_.size()) return false;

    if (!CanUseAbility()) {
        ConsumeOverloads();
        return false;
    }

    Ability& ability = *abilities_[index];
    if (!ability.CanUse(*this)) return false;
    if (ability.RequiresTarget() &&
        !ability.IsValidTarget(*this, target, field, manager)) {
        return false;
    }
    ability.Use(*this, target, field, manager);
    return true;
}

int Robot::GainExperience(int amount) {
    int ups = stats_.GainExperience(amount);
    pending_rank_ups_ += ups;
    return ups;
}

int Robot::ConsumePendingRankUps() {
    int result = pending_rank_ups_;
    pending_rank_ups_ = 0;
    return result;
}

void Robot::AddStatus(std::unique_ptr<Status> status) {
    if (!status) return;

    for (auto& existing : statuses_) {
        if (existing->CanMergeWith(*status)) {
            existing->MergeWith(*status);
            return;
        }
    }

    status->OnApply(*this);
    statuses_.push_back(std::move(status));
}

bool Robot::UpgradeAbility(std::size_t index) {
    if (index >= abilities_.size()) return false;
    if (!abilities_[index]->CanUpgrade()) return false;
    abilities_[index]->Upgrade();
    return true;
} 

void Robot::ProcessStatusesOnTurnEnd() {
    for (auto& status : statuses_) {
        status->OnTurnEnd(*this);
    }
    RemoveExpiredStatuses();
}

bool Robot::CanMove() const {
    for (const auto& status : statuses_) {
        if (status->BlocksMovement()) return false;
    }
    return true;
}

bool Robot::CanUseAbility() const {
    for (const auto& status : statuses_) {
        if (status->BlocksAbility()) return false;
    }
    return true;
}

void Robot::ConsumeOverloads() {
    for (auto& status : statuses_) {
        if (status->GetStatusId() == "overload") {
            Overload* overload = static_cast<Overload*>(status.get());
            overload->Consume();
        }
    }
    RemoveExpiredStatuses();
}

void Robot::RemoveExpiredStatuses() {
    statuses_.erase(
        std::remove_if(statuses_.begin(), statuses_.end(),
                       [](const std::unique_ptr<Status>& status) {
                           return status->IsExpired();
                       }),
        statuses_.end());
}

void Robot::ApplyCellStatuses(Cell& cell) {
    if (!cell.HasStatuses()) return;
    auto status = cell.RemoveRandomStatus();
    if (status) {
        AddStatus(std::move(status));
    }
}

const std::vector<std::unique_ptr<Status>>& Robot::GetStatuses() const {
    return statuses_;
}

int Robot::GetTotalShieldValue() const {
    int total = 0;
    for (const auto& status : statuses_) {
        if (status->GetStatusId() == "shield") {
            const Shield* shield = static_cast<const Shield*>(status.get());
            total += shield->GetShieldValue();
        }
    }
    return total;
}

void Robot::RestoreFullEnergy() {
    stats_.RestoreEnergy(stats_.GetMaxEnergy());
}

void Robot::ClearStatuses() {
    statuses_.clear();
}
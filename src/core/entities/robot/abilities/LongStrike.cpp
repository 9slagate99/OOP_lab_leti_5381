#include "core/entities/robot/abilities/LongStrike.h"

#include "core/entities/robot/Robot.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/entities/statuses/Burning.h"
#include "core/field/Field.h"

const int LongStrike::kRadius;
const int LongStrike::kEnergyCost;
const int LongStrike::kBurningDuration;

LongStrike::LongStrike()
    : damage_(25), upgrade_count_(0) {}

bool LongStrike::CanUse(const Robot& caster) const {
    return caster.GetStats().GetEnergy() >= kEnergyCost;
}

bool LongStrike::RequiresTarget() const {
    return true;
}

bool LongStrike::IsValidTarget(const Robot& caster, const Position& target,
                               const Field& field, const RobotManager& manager) const {
    if (!field.IsValidPosition(target)) return false;
    if (!field.IsInSight(caster.GetPosition(), target, kRadius)) return false;
    const Robot* target_robot = manager.FindRobotAt(target);
    if (target_robot == nullptr || !target_robot->IsAlive()) return false;
    return target_robot->IsEnemyWith(caster);
}

void LongStrike::Use(Robot& caster, const Position& target,
                     const Field& field, RobotManager& manager) {
    if (!CanUse(caster)) return;
    if (!IsValidTarget(caster, target, field, manager)) return;

    Robot* target_robot = manager.FindRobotAt(target);
    if (target_robot == nullptr) return;

    target_robot->TakeDamageFrom(damage_, &caster);
    if (target_robot->IsAlive()) {
        target_robot->AddStatus(std::make_unique<Burning>(kBurningDuration));
    }
    caster.SpendEnergy(kEnergyCost);
}

int LongStrike::GetEnergyCost() const {
    return kEnergyCost;
}

std::string LongStrike::GetName() const {
    return "Long Strike";
}

std::string LongStrike::GetAbilityId() const {
    return "long_strike";
}

std::string LongStrike::GetDescription() const {
    return "damage: " + std::to_string(damage_) +
           ", radius: " + std::to_string(kRadius) +
           ", cost: " + std::to_string(kEnergyCost) +
           ", applies Burning (" + std::to_string(kBurningDuration) + " turns)";
}

bool LongStrike::CanUpgrade() const {
    return upgrade_count_ < kMaxUpgrades;
}

void LongStrike::Upgrade() {
    if (!CanUpgrade()) return;
    damage_ += kDamageBonus;
    ++upgrade_count_;
}

std::string LongStrike::GetUpgradeDescription() const {
    return "damage + " + std::to_string(kDamageBonus) +
           " (current: " + std::to_string(damage_) + ")";
}

std::vector<int> LongStrike::GetSaveParams() const {
    return {damage_, upgrade_count_};
}

bool LongStrike::LoadFromParams(const std::vector<int>& params) {
    if (params.size() != 2 || params[0] <= 0) return false;
    if (params[1] < 0 || params[1] > kMaxUpgrades) return false;
    damage_ = params[0];
    upgrade_count_ = params[1];
    return true;
}
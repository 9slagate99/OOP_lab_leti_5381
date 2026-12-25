#include "core/entities/robot/abilities/Teleportation.h"

#include "core/entities/robot/Robot.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"

const int Teleportation::kRadius;
const int Teleportation::kMinEnergyCost;
const int Teleportation::kEnergyReduction;

Teleportation::Teleportation()
    : energy_cost_(20), upgrade_count_(0) {}

bool Teleportation::CanUse(const Robot& caster) const {
    return caster.GetStats().GetEnergy() >= energy_cost_;
}

bool Teleportation::RequiresTarget() const {
    return true;
}

bool Teleportation::IsValidTarget(const Robot& caster, const Position& target,
                                  const Field& field, const RobotManager& manager) const {
    if (!field.IsValidPosition(target)) return false;
    if (!field.IsPassable(target)) return false;
    if (!field.IsInSight(caster.GetPosition(), target, kRadius)) return false;
    if (manager.FindRobotAt(target) != nullptr) return false;
    return true;
}

void Teleportation::Use(Robot& caster, const Position& target,
                        const Field& field, RobotManager& manager) {
    if (!CanUse(caster)) return;
    if (!IsValidTarget(caster, target, field, manager)) return;

    caster.SetPosition(target);
    caster.SpendEnergy(energy_cost_);
}

int Teleportation::GetEnergyCost() const {
    return energy_cost_;
}

std::string Teleportation::GetName() const {
    return "Teleportation";
}

std::string Teleportation::GetAbilityId() const {
    return "teleportation";
}

std::string Teleportation::GetDescription() const {
    return "radius: " + std::to_string(kRadius) +
           ", cost: " + std::to_string(energy_cost_);
}

bool Teleportation::CanUpgrade() const {
    return upgrade_count_ < kMaxUpgrades &&
           energy_cost_ - kEnergyReduction >= kMinEnergyCost;
}

void Teleportation::Upgrade() {
    if (!CanUpgrade()) return;
    energy_cost_ -= kEnergyReduction;
    ++upgrade_count_;
}

std::string Teleportation::GetUpgradeDescription() const {
    return "cost -" + std::to_string(kEnergyReduction) +
           " (current: " + std::to_string(energy_cost_) + ")";
}

std::vector<int> Teleportation::GetSaveParams() const {
    return {energy_cost_, upgrade_count_};
}

bool Teleportation::LoadFromParams(const std::vector<int>& params) {
    if (params.size() != 2 || params[0] < kMinEnergyCost) return false;
    if (params[1] < 0 || params[1] > kMaxUpgrades) return false;
    energy_cost_ = params[0];
    upgrade_count_ = params[1];
    return true;
}
#include "core/entities/robot/abilities/Healing.h"

#include "core/entities/robot/Robot.h"
#include "core/entities/statuses/Shield.h"

const int Healing::kEnergyCost;

Healing::Healing()
    : heal_amount_(30), upgrade_count_(0) {}

bool Healing::CanUse(const Robot& caster) const {
    return caster.GetStats().GetEnergy() >= kEnergyCost;
}

bool Healing::RequiresTarget() const {
    return false;
}

bool Healing::IsValidTarget(const Robot& /*caster*/, const Position& /*target*/,
                            const Field& /*field*/, const RobotManager& /*manager*/) const {
    return true;
}

void Healing::Use(Robot& caster, const Position& /*target*/,
                  const Field& /*field*/, RobotManager& /*manager*/) {
    if (!CanUse(caster)) return;

    int overheal = caster.Heal(heal_amount_);
    if (overheal > 0) {
        caster.AddStatus(std::make_unique<Shield>(overheal));
    }
    caster.SpendEnergy(kEnergyCost);
}

int Healing::GetEnergyCost() const {
    return kEnergyCost;
}

std::string Healing::GetName() const {
    return "Healing";
}

std::string Healing::GetAbilityId() const {
    return "healing";
}

std::string Healing::GetDescription() const {
    return "heal: " + std::to_string(heal_amount_) +
           ", cost: " + std::to_string(kEnergyCost) +
           ", overheal becomes Shield";
}

bool Healing::CanUpgrade() const {
    return upgrade_count_ < kMaxUpgrades;
}

void Healing::Upgrade() {
    if (!CanUpgrade()) return;
    heal_amount_ += kHealBonus;
    ++upgrade_count_;
}

std::string Healing::GetUpgradeDescription() const {
    return "heal +" + std::to_string(kHealBonus) +
           " (current: " + std::to_string(heal_amount_) + ")";
}
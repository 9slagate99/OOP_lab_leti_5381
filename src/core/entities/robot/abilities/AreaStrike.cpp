#include "core/entities/robot/abilities/AreaStrike.h"

#include "core/entities/robot/Robot.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/entities/statuses/Overload.h"
#include "core/field/Field.h"

const int AreaStrike::kEnergyCost;

AreaStrike::AreaStrike()
    : radius_(1), damage_(15), upgrade_count_(0) {}

bool AreaStrike::CanUse(const Robot& caster) const {
    return caster.GetStats().GetEnergy() >= kEnergyCost;
}

bool AreaStrike::RequiresTarget() const {
    return false;
}

bool AreaStrike::IsValidTarget(const Robot& /*caster*/, const Position& /*target*/,
                               const Field& /*field*/, const RobotManager& /*manager*/) const {
    return true;
}

void AreaStrike::Use(Robot& caster, const Position& /*target*/,
                     const Field& field, RobotManager& manager) {
    if (!CanUse(caster)) return;

    Position center = caster.GetPosition();
    std::vector<Robot*> all_robots = manager.GetAllRobots();
    for (Robot* robot : all_robots) {
        if (robot == &caster || !robot->IsAlive()) continue;
        if (!field.IsInSight(center, robot->GetPosition(), radius_)) continue;

        robot->TakeDamageFrom(damage_, &caster);
        if (robot->IsAlive()) {
            robot->AddStatus(std::make_unique<Overload>());
        }
    }
    caster.SpendEnergy(kEnergyCost);
}

int AreaStrike::GetEnergyCost() const {
    return kEnergyCost;
}

std::string AreaStrike::GetName() const {
    return "Area Strike";
}

std::string AreaStrike::GetAbilityId() const {
    return "area_strike";
}

std::string AreaStrike::GetDescription() const {
    return "damage: " + std::to_string(damage_) +
           ", radius: " + std::to_string(radius_) +
           ", cost: " + std::to_string(kEnergyCost) +
           ", applies Overload";
}

bool AreaStrike::CanUpgrade() const {
    return upgrade_count_ < kMaxUpgrades;
}

void AreaStrike::Upgrade() {
    if (!CanUpgrade()) return;
    radius_ += kRadiusBonus;
    ++upgrade_count_;
}

std::string AreaStrike::GetUpgradeDescription() const {
    return "radius + " + std::to_string(kRadiusBonus) +
           " (current: " + std::to_string(radius_) + ")";
}

std::vector<int> AreaStrike::GetSaveParams() const {
    return {radius_, damage_, upgrade_count_};
}

bool AreaStrike::LoadFromParams(const std::vector<int>& params) {
    if (params.size() != 3) return false;
    if (params[0] < 1 || params[1] <= 0) return false;
    if (params[2] < 0 || params[2] > kMaxUpgrades) return false;
    radius_ = params[0];
    damage_ = params[1];
    upgrade_count_ = params[2];
    return true;
}
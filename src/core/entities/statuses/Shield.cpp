#include "core/entities/statuses/Shield.h"

#include "core/entities/robot/Robot.h"

Shield::Shield(int shield_value) : shield_value_(shield_value) {}

std::string Shield::GetStatusId() const {
    return "shield";
}

std::string Shield::GetName() const {
    return "Shield";
}

void Shield::OnApply(Robot& /*target*/) {}

void Shield::OnTurnEnd(Robot& /*target*/) {}

bool Shield::BlocksMovement() const {
    return false;
}

bool Shield::BlocksAbility() const {
    return false;
}

int Shield::ProcessIncomingDamage(int damage) {
    if (damage <= shield_value_) {
        shield_value_ -= damage;
        return 0;
    } else {
        int remaining = damage - shield_value_;
        shield_value_ = 0;
        return remaining;
    }
}

bool Shield::IsExpired() const {
    return shield_value_ <= 0;
}

bool Shield::CanMergeWith(const Status& other) const {
    return other.GetStatusId() == "shield";
}

void Shield::MergeWith(Status& other) {
    if (other.GetStatusId() == "shield") {
        Shield& other_shield = static_cast<Shield&>(other);
        shield_value_ += other_shield.shield_value_;
    }
}

std::vector<int> Shield::GetSaveParams() const { return {shield_value_}; }

bool Shield::LoadFromParams(const std::vector<int>& params) {
    if (params.size() != 1 || params[0] <= 0) return false;
    shield_value_ = params[0];
    return true;
}
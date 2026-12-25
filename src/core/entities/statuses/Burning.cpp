#include "core/entities/statuses/Burning.h"

#include "core/entities/robot/Robot.h"

Burning::Burning(int duration)
    : duration_(duration), damage_per_turn_(10) {}

std::string Burning::GetStatusId() const {
    return "burning";
}

std::string Burning::GetName() const {
    return "Burning";
}

void Burning::OnApply(Robot& /*target*/) {}

void Burning::OnTurnEnd(Robot& target) {
    target.TakeDamage(damage_per_turn_);
    --duration_;
}

bool Burning::BlocksMovement() const {
    return false;
}

bool Burning::BlocksAbility() const {
    return false;
}

int Burning::ProcessIncomingDamage(int damage) {
    return damage;
}

bool Burning::IsExpired() const {
    return duration_ <= 0;
}

bool Burning::CanMergeWith(const Status& other) const {
    return other.GetStatusId() == "burning";
}

void Burning::MergeWith(Status& other) {
    if (other.GetStatusId() == "burning") {
        Burning& other_burning = static_cast<Burning&>(other);
        duration_ += other_burning.duration_;
    }
}

std::vector<int> Burning::GetSaveParams() const {
    return {duration_, damage_per_turn_};
}

bool Burning::LoadFromParams(const std::vector<int>& params) {
    if (params.size() != 2 || params[0] <= 0 || params[1] <= 0) return false;
    duration_ = params[0];
    damage_per_turn_ = params[1];
    return true;
}
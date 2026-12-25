#include "core/entities/statuses/Slowdown.h"

#include "core/entities/robot/Robot.h"

Slowdown::Slowdown() : duration_(2) {}  // [CHANGED] было 1

std::string Slowdown::GetStatusId() const {
    return "slowdown";
}

std::string Slowdown::GetName() const {
    return "Slowdown";
}

void Slowdown::OnApply(Robot& /*target*/) {}

void Slowdown::OnTurnEnd(Robot& /*target*/) {
    --duration_;
}

bool Slowdown::BlocksMovement() const {
    return true;
}

bool Slowdown::BlocksAbility() const {
    return false;
}

int Slowdown::ProcessIncomingDamage(int damage) {
    return damage;
}

bool Slowdown::IsExpired() const {
    return duration_ <= 0;
}

bool Slowdown::CanMergeWith(const Status& other) const {
    return other.GetStatusId() == "slowdown";
}

void Slowdown::MergeWith(Status& other) {
    if (other.GetStatusId() == "slowdown") {
        ++duration_;
    }
}

std::vector<int> Slowdown::GetSaveParams() const { return {duration_}; }

bool Slowdown::LoadFromParams(const std::vector<int>& params) {
    if (params.size() != 1 || params[0] <= 0) return false;
    duration_ = params[0];
    return true;
}
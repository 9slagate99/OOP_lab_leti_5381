#include "core/entities/statuses/Overload.h"

#include "core/entities/robot/Robot.h"

Overload::Overload() : consumed_(false) {}

std::string Overload::GetStatusId() const {
    return "overload";
}

std::string Overload::GetName() const {
    return "Overload";
}

void Overload::OnApply(Robot& /*target*/) {}

void Overload::OnTurnEnd(Robot& /*target*/) {}

bool Overload::BlocksMovement() const {
    return false;
}

bool Overload::BlocksAbility() const {
    return !consumed_;
}

int Overload::ProcessIncomingDamage(int damage) {
    return damage;
}

bool Overload::IsExpired() const {
    return consumed_;
}

bool Overload::CanMergeWith(const Status& other) const {
    return other.GetStatusId() == "overload";
}

void Overload::MergeWith(Status& /*other*/) {}

void Overload::Consume() {
    consumed_ = true;
}

std::vector<int> Overload::GetSaveParams() const { return {consumed_ ? 1 : 0}; }

bool Overload::LoadFromParams(const std::vector<int>& params) {
    if (params.size() != 1 || (params[0] != 0 && params[0] != 1)) return false;
    consumed_ = params[0] != 0;
    return true;
}
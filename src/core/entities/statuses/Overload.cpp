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
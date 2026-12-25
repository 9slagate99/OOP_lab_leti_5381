#include "core/entities/stats/Stats.h"

#include <algorithm>
#include <stdexcept>

Stats::Stats(int max_hp, int atk, int heal, int max_en, int needed_rank_exp, int sight_range) :
    hp_(max_hp),
    max_hp_(max_hp),
    atk_(atk),
    heal_(heal),
    en_(max_en),
    max_en_(max_en),
    exp_(0),
    needed_rank_exp_(needed_rank_exp),
    rank_(1),
    sight_range_(sight_range) {
    if (max_hp <= 0 || atk <= 0 || heal <= 0 || max_en <= 0 || needed_rank_exp <= 0 || sight_range < 0) {
        throw std::invalid_argument("Robot stats must be positive");
    }
}

void Stats::TakeDamage(int dmg) {
    if (dmg < 0) return;
    hp_ = std::max(0, hp_ - dmg);
}

int Stats::HealAlly(int amount) {
    if (amount < 0) return 0;
    int missing_health = max_hp_ - hp_;
    int overheal = std::max(0, amount - missing_health);
    hp_ = std::min(max_hp_, hp_ + amount);
    return overheal;
}

void Stats::SpendEnergy(int amount) {
    if (amount < 0) return;
    if (en_ < amount) return;
    en_ -= amount;
}

void Stats::RestoreEnergy(int amount) {
    if (amount < 0) return;
    en_ = std::min(max_en_, en_ + amount);
}

int Stats::GainExperience(int amount) {
    if (amount < 0) return 0;
    exp_ += amount;
    int rank_ups = 0;
    while (exp_ >= needed_rank_exp_) {
        exp_ -= needed_rank_exp_;
        RankUp();
        ++rank_ups;
    }
    return rank_ups;
}

int Stats::GetExperienceReward() const {
    return rank_ * kRankUpMultiplier;
}

void Stats::RankUp() {
    ++rank_;
    max_hp_ += kRankHealthBonus;
    hp_ = max_hp_;
    atk_ += kRankAttackBonus;
    heal_ += kRankHealBonus;
    max_en_ += kRankEnergyBonus;
    en_ = max_en_;
}

void Stats::SetHealth(int hp) {
    if (hp < 0 || hp > max_hp_) {
        throw std::invalid_argument("HP must be between 0 and max_hp");
    }
    hp_ = hp;
}

void Stats::SetEnergy(int en) {
    if (en < 0 || en > max_en_) {
        throw std::invalid_argument("Energy must be between 0 and max_en");
    }
    en_ = en;
}

void Stats::SetExperience(int exp) {
    if (exp < 0) {
        throw std::invalid_argument("Experience cannot be negative");
    }
    exp_ = exp;
}

void Stats::SetRank(int rank) {
    if (rank < 1) {
        throw std::invalid_argument("Rank must be at least 1");
    }
    rank_ = rank;
}
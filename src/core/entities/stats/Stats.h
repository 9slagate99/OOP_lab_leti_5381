#ifndef STATS_H_
#define STATS_H_

class Stats {
public:
    Stats(int max_hp, int atk, int heal, int max_en, int needed_rank_exp, int sight_range);
    int GetHealth() const { return hp_; }
    int GetMaxHealth() const { return max_hp_; }
    int GetAttack() const { return atk_; }
    int GetHeal() const { return heal_; }
    int GetEnergy() const { return en_; }
    int GetMaxEnergy() const { return max_en_; }
    int GetExperience() const { return exp_; }
    int GetNeededRankExp() const { return needed_rank_exp_; }
    int GetRank() const { return rank_; }
    int GetSightRange() const { return sight_range_; }
    bool IsAlive() const { return hp_ > 0; }

    void TakeDamage(int dmg);
    int HealAlly(int amount);
    void SpendEnergy(int amount);
    void RestoreEnergy(int amount);
    int GainExperience(int amount); 
    int GetExperienceReward() const;

    void SetHealth(int hp);
    void SetEnergy(int en);
    void SetExperience(int exp);
    void SetRank(int rank);

private:
    void RankUp();
    static const int kRankHealthBonus = 10;
    static const int kRankAttackBonus = 5;
    static const int kRankHealBonus = 5;
    static const int kRankEnergyBonus = 5;
    static const int kRankUpMultiplier = 50;

    int hp_;
    int max_hp_;
    int atk_;
    int heal_;
    int en_;
    int max_en_;
    int exp_;
    int needed_rank_exp_;
    int rank_;
    int sight_range_;
};

#endif
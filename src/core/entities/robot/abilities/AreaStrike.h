#ifndef AREA_STRIKE_H_
#define AREA_STRIKE_H_

#include "core/entities/robot/abilities/Ability.h"

class AreaStrike : public Ability {
public:
    AreaStrike();

    virtual bool CanUse(const Robot& caster) const override;
    virtual bool RequiresTarget() const override;
    virtual bool IsValidTarget(const Robot& caster, const Position& target,
                               const Field& field, const RobotManager& manager) const override;
    virtual void Use(Robot& caster, const Position& target,
                     const Field& field, RobotManager& manager) override;
    virtual int GetEnergyCost() const override;
    virtual std::string GetName() const override;
    virtual std::string GetAbilityId() const override;
    virtual std::string GetDescription() const override;
    virtual bool CanUpgrade() const override;
    virtual void Upgrade() override;
    virtual std::string GetUpgradeDescription() const override;
    virtual std::vector<int> GetSaveParams() const override;
    virtual bool LoadFromParams(const std::vector<int>& params) override;
private:
    static const int kEnergyCost = 10;
    static const int kRadiusBonus = 1;
    static const int kMaxUpgrades = 3;

    int radius_;
    int damage_;
    int upgrade_count_;
};

#endif
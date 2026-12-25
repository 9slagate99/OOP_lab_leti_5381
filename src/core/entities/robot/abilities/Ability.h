#ifndef ABILITY_H_
#define ABILITY_H_

#include <memory>
#include <string>
#include <vector>

class Robot;
class Field;
class RobotManager;
class Position;

class Ability {
public:
    virtual ~Ability() = default;

    virtual bool CanUse(const Robot& caster) const = 0;
    virtual bool RequiresTarget() const = 0;
    virtual bool IsValidTarget(const Robot& caster, const Position& target,
                               const Field& field, const RobotManager& manager) const = 0;
    virtual void Use(Robot& caster, const Position& target,
                     const Field& field, RobotManager& manager) = 0;
    virtual int GetEnergyCost() const = 0;
    virtual std::string GetName() const = 0;

    virtual std::string GetAbilityId() const = 0;
    virtual std::string GetDescription() const = 0;
    virtual bool CanUpgrade() const = 0;
    virtual void Upgrade() = 0;
    virtual std::string GetUpgradeDescription() const = 0;
    virtual std::vector<int> GetSaveParams() const = 0;
    virtual bool LoadFromParams(const std::vector<int>& params) = 0;
};

#endif
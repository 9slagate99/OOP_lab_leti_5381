#ifndef BURNING_H_
#define BURNING_H_

#include "core/entities/statuses/Status.h"

class Burning : public Status {
public:
    explicit Burning(int duration);

    virtual std::string GetStatusId() const override;
    virtual std::string GetName() const override;
    virtual void OnApply(Robot& target) override;
    virtual void OnTurnEnd(Robot& target) override;
    virtual bool BlocksMovement() const override;
    virtual bool BlocksAbility() const override;
    virtual int ProcessIncomingDamage(int damage) override;
    virtual bool IsExpired() const override;
    virtual bool CanMergeWith(const Status& other) const override;
    virtual void MergeWith(Status& other) override;
    virtual std::vector<int> GetSaveParams() const override;
    virtual bool LoadFromParams(const std::vector<int>& params) override;
private:
    int duration_;
    int damage_per_turn_;
};

#endif
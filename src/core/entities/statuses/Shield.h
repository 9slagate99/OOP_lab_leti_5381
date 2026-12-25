#ifndef SHIELD_H_
#define SHIELD_H_

#include "core/entities/statuses/Status.h"

class Shield : public Status {
public:
    explicit Shield(int shield_value);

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

    int GetShieldValue() const { return shield_value_; }
    virtual std::vector<int> GetSaveParams() const override;
    virtual bool LoadFromParams(const std::vector<int>& params) override;
private:
    int shield_value_;
};

#endif
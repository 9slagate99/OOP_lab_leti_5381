#ifndef OVERLOAD_H_
#define OVERLOAD_H_

#include "core/entities/statuses/Status.h"

class Overload : public Status {
public:
    Overload();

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
    void Consume();

private:
    bool consumed_;
};

#endif
#ifndef STATUS_H_
#define STATUS_H_

#include <string>
#include <vector>

class Robot;

class Status {
public:
    virtual ~Status() = default;

    virtual std::string GetStatusId() const = 0;
    virtual std::string GetName() const = 0;
    virtual void OnApply(Robot& target) = 0;
    virtual void OnTurnEnd(Robot& target) = 0;
    virtual bool BlocksMovement() const = 0;
    virtual bool BlocksAbility() const = 0;
    virtual int ProcessIncomingDamage(int damage) = 0;
    virtual bool IsExpired() const = 0;
    virtual bool CanMergeWith(const Status& other) const = 0;
    virtual void MergeWith(Status& other) = 0;
    virtual std::vector<int> GetSaveParams() const = 0;
    virtual bool LoadFromParams(const std::vector<int>& params) = 0;
};

#endif
#ifndef SAVE_ENTITY_VALIDATOR_H_
#define SAVE_ENTITY_VALIDATOR_H_

#include "core/entities/robot/abilities/AbilityFactory.h"
#include "core/entities/statuses/StatusFactory.h"
#include "core/save/SaveData.h"

class SaveEntityValidator {
public:
    bool AreEntitiesLoadable(const SaveData& data) const;

private:
    AbilityFactory ability_factory_;
    StatusFactory status_factory_;
};

#endif
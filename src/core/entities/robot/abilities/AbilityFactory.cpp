#include "core/entities/robot/abilities/AbilityFactory.h"
#include "core/entities/robot/abilities/AreaStrike.h"
#include "core/entities/robot/abilities/Healing.h"
#include "core/entities/robot/abilities/LongStrike.h"
#include "core/entities/robot/abilities/Teleportation.h"

std::vector<std::string> AbilityFactory::GetAllAbilityIds() const {
    return {"area_strike", "long_strike", "healing", "teleportation"};
}

std::unique_ptr<Ability> AbilityFactory::Create(const std::string& id) const {
    if (id == "area_strike") {
        return std::make_unique<AreaStrike>();
    }
    if (id == "long_strike") return std::make_unique<LongStrike>();
    if (id == "healing") return std::make_unique<Healing>();
    if (id == "teleportation") {
        return std::make_unique<Teleportation>();
    }
    return nullptr;
}

std::unique_ptr<Ability> AbilityFactory::Load(const std::string& id,
                                              const std::vector<int>& params) const {
    std::unique_ptr<Ability> ability = Create(id);
    if (ability == nullptr || !ability->LoadFromParams(params)) {
        return nullptr;
    }
    return ability;
}
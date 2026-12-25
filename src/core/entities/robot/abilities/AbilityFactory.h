#ifndef ABILITY_FACTORY_H_
#define ABILITY_FACTORY_H_

#include <memory>
#include <string>
#include <vector>

class Ability;

class AbilityFactory {
public:
    AbilityFactory() = default;
    std::vector<std::string> GetAllAbilityIds() const;
    std::unique_ptr<Ability> Create(const std::string& id) const;
    std::unique_ptr<Ability> Load(const std::string& id,
                                  const std::vector<int>& params) const;
};

#endif
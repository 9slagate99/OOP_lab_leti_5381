#ifndef RANK_UP_MENU_H_
#define RANK_UP_MENU_H_

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Ability;
class Robot;

class RankUpMenu {
public:
    void ProcessPendingRankUps(Robot& robot);

private:
    using Option = std::pair<std::string, std::function<void()>>;
    using AbilityFactory = std::function<std::unique_ptr<Ability>()>;

    void HandleRankUp(Robot& robot);
    void TryAddNewAbilityOption(std::vector<Option>& options,
                                Robot& robot,
                                const std::string& ability_id,
                                const Ability& template_ability,
                                AbilityFactory factory);
};

#endif
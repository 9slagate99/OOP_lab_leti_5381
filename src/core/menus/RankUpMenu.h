#ifndef RANK_UP_MENU_H_
#define RANK_UP_MENU_H_

#include <functional>
#include <string>
#include <vector>
#include "core/menus/MenuPresenter.h"

class Robot;
class InputSystem;
class Renderer;

class RankUpMenu {
public:
    void ProcessPendingRankUps(Robot& robot, InputSystem& input_system,
                               Renderer& renderer, bool allow_upgrades) const;

private:
    using Action = std::function<void()>;

    void HandleRankUp(Robot& robot, InputSystem& input_system,
                      Renderer& renderer, bool allow_upgrades) const;
    void AddNewAbilityOptions(Robot& robot, std::vector<std::string>& descriptions,
                              std::vector<Action>& actions) const;
    void AddUpgradeOptions(Robot& robot, std::vector<std::string>& descriptions,
                           std::vector<Action>& actions) const;
    bool HasAbility(const Robot& robot, const std::string& ability_id) const;

    MenuPresenter presenter_;
};

#endif
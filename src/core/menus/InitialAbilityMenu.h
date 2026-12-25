#ifndef INITIAL_ABILITY_MENU_H_
#define INITIAL_ABILITY_MENU_H_

#include "core/menus/MenuPresenter.h"

class Robot;
class InputSystem;
class Renderer;

class InitialAbilityMenu {
public:
    void ChooseInitialAbility(Robot& robot, InputSystem& input_system,
                              Renderer& renderer) const;

private:
    MenuPresenter presenter_;
};

#endif
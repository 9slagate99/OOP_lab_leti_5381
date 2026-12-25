#ifndef DIFFICULTY_MENU_H_
#define DIFFICULTY_MENU_H_

#include "core/game/settings/Difficulty.h"
#include "core/menus/MenuPresenter.h"

class InputSystem;
class Renderer;

class DifficultyMenu {
public:
    Difficulty Show(InputSystem& input_system, Renderer& renderer) const;

private:
    MenuPresenter presenter_;
};

#endif
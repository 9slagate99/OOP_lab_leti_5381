#ifndef IN_GAME_MENU_H_
#define IN_GAME_MENU_H_

#include "core/menus/MenuPresenter.h"

class InputSystem;
class Renderer;

class InGameMenu {
public:
    enum class Choice {
        Continue,
        Save,
        Load,
        QuitToMain,
        QuitGame
    };

    Choice Show(InputSystem& input_system, Renderer& renderer) const;

private:
    MenuPresenter presenter_;
};

#endif
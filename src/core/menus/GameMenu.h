#ifndef GAME_MENU_H_
#define GAME_MENU_H_

#include "core/menus/MenuPresenter.h"

class InputSystem;
class Renderer;

class GameMenu {
public:
    enum class Choice {
        NewGameRandom,
        NewGameEndless,
        NewGameFixed,
        LoadGame,
        Quit
    };

    Choice Show(InputSystem& input_system, Renderer& renderer) const;

private:
    MenuPresenter presenter_;
};

#endif
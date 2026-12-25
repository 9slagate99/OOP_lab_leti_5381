#include "core/menus/GameMenu.h"
#include <string>
#include <vector>

GameMenu::Choice GameMenu::Show(InputSystem& input_system, Renderer& renderer) const {
    const std::vector<std::string> options = {
        "New game (random levels)",
        "New game (endless)",
        "New game (fixed levels)",
        "Load game",
        "Quit"
    };
    switch (presenter_.Choose("\n=== Main Menu ===", options, input_system, renderer)) {
        case 0: return Choice::NewGameRandom;
        case 1: return Choice::NewGameEndless;
        case 2: return Choice::NewGameFixed;
        case 3: return Choice::LoadGame;
        default: return Choice::Quit;
    }
}
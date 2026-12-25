#include "core/menus/InGameMenu.h"
#include <string>
#include <vector>

InGameMenu::Choice InGameMenu::Show(InputSystem& input_system, Renderer& renderer) const {
    const std::vector<std::string> options = {
        "Continue",
        "Save game",
        "Load game",
        "Main menu",
        "Quit game"
    };
    switch (presenter_.Choose("\n=== Game Menu ===", options, input_system, renderer)) {
        case 0: return Choice::Continue;
        case 1: return Choice::Save;
        case 2: return Choice::Load;
        case 3: return Choice::QuitToMain;
        default: return Choice::QuitGame;
    }
}
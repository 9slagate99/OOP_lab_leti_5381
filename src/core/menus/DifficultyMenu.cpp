#include "core/menus/DifficultyMenu.h"
#include <string>
#include <vector>

Difficulty DifficultyMenu::Show(InputSystem& input_system, Renderer& renderer) const {
    const std::vector<std::string> options = {
        "Easy (weaker enemies, no modifiers)",
        "Normal (1 random modifier)",
        "Hard (stronger enemies, 2 random modifiers)"
    };
    switch (presenter_.Choose("\n=== Difficulty ===", options, input_system, renderer)) {
        case 0: return Difficulty::Easy;
        case 1: return Difficulty::Normal;
        default: return Difficulty::Hard;
    }
}
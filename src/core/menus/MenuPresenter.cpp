#include "core/menus/MenuPresenter.h"
#include "core/input/InputSystem.h"
#include "renderer/Renderer.h"

std::size_t MenuPresenter::Choose(const std::string& title,
                                  const std::vector<std::string>& options,
                                  InputSystem& input_system, Renderer& renderer) const {
    renderer.PrintMessage(title);
    for (std::size_t i = 0; i < options.size(); ++i) {
        renderer.PrintMessage("  " + std::to_string(i + 1) + ". " + options[i]);
    }
    int max_choice = static_cast<int>(options.size());
    while (true) {
        renderer.PrintPrompt("Choice (1-" + std::to_string(max_choice) + "): ");
        int choice = 0;
        ReadStatus status = input_system.ReadInt(1, max_choice, choice);
        if (status == ReadStatus::Success) {
            return static_cast<std::size_t>(choice - 1);
        }
        if (status == ReadStatus::EndOfInput) {
            return options.size() - 1;
        }
        renderer.PrintMessage("Error: please enter a number from 1 to " +
                              std::to_string(max_choice) + ".");
    }
}
#include "core/game/utilities/TargetSelector.h"
#include "core/input/InputSystem.h"
#include "renderer/Renderer.h"

bool TargetSelector::TryRead(Position& target, InputSystem& input_system,
                             Renderer& renderer) const {
    while (true) {
        renderer.PrintPrompt("Enter target (x y): ");
        int x = 0;
        int y = 0;
        ReadStatus status = input_system.ReadCoordinates(x, y);
        if (status == ReadStatus::Success) {
            target = Position(x - 1, y - 1);
            return true;
        }
        if (status == ReadStatus::EndOfInput) {
            return false;
        }
        renderer.PrintMessage("Error: invalid coordinates. Please enter two numbers (x y).");
    }
}
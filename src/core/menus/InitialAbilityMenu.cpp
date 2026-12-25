#include "core/menus/InitialAbilityMenu.h"
#include <memory>
#include <string>
#include <vector>
#include "core/entities/robot/Robot.h"
#include "core/entities/robot/abilities/Ability.h"
#include "core/entities/robot/abilities/AbilityFactory.h"
#include "core/input/InputSystem.h"
#include "renderer/Renderer.h"

void InitialAbilityMenu::ChooseInitialAbility(Robot& robot, InputSystem& input_system,
                                              Renderer& renderer) const {
    AbilityFactory factory;
    std::vector<std::unique_ptr<Ability>> available;
    std::vector<std::string> descriptions;
    for (const std::string& id : factory.GetAllAbilityIds()) {
        available.push_back(factory.Create(id));
        descriptions.push_back(available.back()->GetName() + " [" +
                               available.back()->GetDescription() + "]");
    }
    std::size_t index = presenter_.Choose("Choose your initial ability:", descriptions,
                                          input_system, renderer);
    renderer.PrintMessage("Ability chosen: " + available[index]->GetName() + "\n");
    robot.AddAbility(std::move(available[index]));
}
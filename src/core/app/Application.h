#ifndef APPLICATION_H_
#define APPLICATION_H_

#include <memory>
#include "core/app/GameLauncher.h"
#include "core/entities/robot/abilities/AbilityFactory.h"
#include "core/input/InputConfig.h"
#include "core/input/InputSystem.h"
#include "core/menus/DifficultyMenu.h"
#include "core/menus/GameMenu.h"
#include "core/save/SaveSystem.h"
#include "renderer/Renderer.h"

class Application {
public:
    Application();
    int Run();

private:
    InputConfig LoadInputConfig();
    bool ProcessMenuChoice(GameMenu::Choice choice);
    void HandleLoadGame();
    void HandleNewGame(GameMenu::Choice choice);

    std::unique_ptr<Renderer> renderer_;
    InputConfig input_config_;
    std::unique_ptr<InputSystem> input_system_;
    SaveSystem save_system_;
    std::unique_ptr<GameLauncher> launcher_;
    bool is_running_;
};

#endif
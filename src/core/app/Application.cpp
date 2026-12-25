#include "core/app/Application.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include "core/game/settings/GameSettingsFactory.h"

Application::Application()
    : renderer_(std::make_unique<Renderer>(std::cout)),
      input_config_(LoadInputConfig()),
      input_system_(std::make_unique<InputSystem>(input_config_, std::cin)),
      save_system_(),
      launcher_(std::make_unique<GameLauncher>(*input_system_, *renderer_, save_system_)),
      is_running_(true) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

InputConfig Application::LoadInputConfig() {
    AbilityFactory ability_factory;
    InputConfig config = InputConfig::LoadFromFile(
        "controls.cfg", ability_factory.GetAllAbilityIds().size());
    if (config.HasWarnings()) {
        renderer_->PrintWarning(config.GetWarningMessage());
    }
    return config;
}

int Application::Run() {
    GameMenu menu;
    while (is_running_) {
        GameMenu::Choice choice = menu.Show(*input_system_, *renderer_);
        if (!ProcessMenuChoice(choice)) {
            is_running_ = false;
        }
    }
    renderer_->PrintGoodbye();
    return 0;
}


bool Application::ProcessMenuChoice(GameMenu::Choice choice) {
    switch (choice) {
        case GameMenu::Choice::NewGameRandom:
        case GameMenu::Choice::NewGameEndless:
        case GameMenu::Choice::NewGameFixed:
            HandleNewGame(choice);
            return !launcher_->ShouldQuit();
        case GameMenu::Choice::LoadGame:
            HandleLoadGame();
            return !launcher_->ShouldQuit();
        case GameMenu::Choice::Quit:
            return false;
    }
    return true;
}

void Application::HandleNewGame(GameMenu::Choice choice) {
    DifficultyMenu difficulty_menu;
    GameSettingsFactory settings_factory;
    GameSettings settings = settings_factory.Create(
        difficulty_menu.Show(*input_system_, *renderer_));
    switch (choice) {
        case GameMenu::Choice::NewGameRandom: launcher_->LaunchRandomGame(settings); break;
        case GameMenu::Choice::NewGameEndless: launcher_->LaunchEndlessGame(settings); break;
        case GameMenu::Choice::NewGameFixed: launcher_->LaunchFixedGame(settings); break;
        default: break;
    }
}

void Application::HandleLoadGame() {
    renderer_->PrintPrompt("Enter save filename: ");
    std::string filename;
    input_system_->ReadLine(filename);
    if (filename.empty()) {
        renderer_->PrintMessage("Load cancelled.");
        return;
    }
    launcher_->LaunchFromSave(filename);
}
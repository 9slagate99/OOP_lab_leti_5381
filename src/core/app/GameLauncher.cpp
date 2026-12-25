#include "core/app/GameLauncher.h"
#include <utility>
#include "core/game/Game.h"
#include "core/game/settings/GameSettingsFactory.h"
#include "core/game/strategies/EndlessLevelStrategy.h"
#include "core/game/strategies/RandomLevelStrategy.h"

GameLauncher::GameLauncher(InputSystem& input_system, Renderer& renderer,
                           const SaveSystem& save_system)
    : input_system_(input_system), renderer_(renderer),
      save_system_(save_system), quit_requested_(false) {}

template<typename Strategy>
std::string GameLauncher::RunGame(Strategy strategy, const GameSettings& settings,
                                  int field_width, int field_height,
                                  const SaveData* save_data) {
    Game<Strategy> game(std::move(strategy), settings, field_width, field_height,
                        input_system_, renderer_, save_system_);
    GameExitReason reason = save_data == nullptr ? game.RunNewGame()
                                                 : game.RunLoadedGame(*save_data);
    if (reason == GameExitReason::QuitGame) {
        quit_requested_ = true;
    }
    if (reason == GameExitReason::LoadRequested) {
        return game.GetRequestedLoadFilename();
    }
    return "";
}

void GameLauncher::LaunchRandomGame(const GameSettings& settings) {
    FollowLoadRequests(RunGame(RandomLevelStrategy(kRandomLevelCount, kFieldWidth, kFieldHeight),
                               settings, kFieldWidth, kFieldHeight, nullptr));
}

void GameLauncher::LaunchEndlessGame(const GameSettings& settings) {
    FollowLoadRequests(RunGame(EndlessLevelStrategy(kFieldWidth, kFieldHeight),
                               settings, kFieldWidth, kFieldHeight, nullptr));
}

void GameLauncher::LaunchFixedGame(const GameSettings& settings) {
    FixedLevelStrategy strategy = CreateFixedStrategy();
    if (strategy.GetLevelLimit() == 0) {
        return;
    }
    FollowLoadRequests(RunGame(std::move(strategy), settings, kFieldWidth, kFieldHeight,
                               nullptr));
}


void GameLauncher::LaunchFromSave(const std::string& filename) {
    FollowLoadRequests(filename);
}

bool GameLauncher::ShouldQuit() const {
    return quit_requested_;
}

void GameLauncher::FollowLoadRequests(std::string next_filename) {
    while (!next_filename.empty() && !quit_requested_) {
        next_filename = RunSavedGame(next_filename);
    }
}

std::string GameLauncher::RunSavedGame(const std::string& filename) {
    SaveData data;
    std::string error;
    if (!save_system_.Load(data, filename, error)) {
        renderer_.PrintLoadFailure(error);
        return "";
    }
    GameSettings settings;
    if (!GameSettingsFactory().TryRestore(data.difficulty, data.modifiers, settings)) {
        renderer_.PrintLoadFailure("Invalid difficulty settings");
        return "";
    }
    renderer_.PrintLoadSuccess(filename);
    if (data.strategy_type == "random") {
        return RunGame(RandomLevelStrategy(data.total_levels, data.field_width,
                                           data.field_height),
                       settings, data.field_width, data.field_height, &data);
    }
    if (data.strategy_type == "endless") {
        return RunGame(EndlessLevelStrategy(data.field_width, data.field_height),
                       settings, data.field_width, data.field_height, &data);
    }
    return RunGame(CreateFixedStrategy(), settings, data.field_width, data.field_height,
                   &data);
}

FixedLevelStrategy GameLauncher::CreateFixedStrategy() const {
    FixedLevelStrategy strategy(save_system_);
    if (strategy.HasWarnings()) {
        renderer_.PrintWarning(strategy.GetWarningMessage());
    }
    return strategy;
}
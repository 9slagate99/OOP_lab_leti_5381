#include "core/game/Game.h"
#include <memory>
#include <utility>
#include "core/game/strategies/EndlessLevelStrategy.h"
#include "core/game/strategies/FixedLevelStrategy.h"
#include "core/game/strategies/RandomLevelStrategy.h"

template<typename Strategy>
Game<Strategy>::Game(Strategy strategy, const GameSettings& settings, int field_width,
                     int field_height, InputSystem& input_system, Renderer& renderer,
                     const SaveSystem& save_system)
    : strategy_(std::move(strategy)),
      settings_(settings),
      field_(field_width, field_height),
      robot_manager_(),
      player_robot_(nullptr),
      renderer_(renderer),
      input_system_(input_system),
      turn_processor_(),
      initial_ability_menu_(),
      in_game_menu_(),
      save_load_handler_(input_system, renderer, save_system),
      save_converter_(),
      player_transfer_(),
      requested_load_filename_(),
      current_level_(0),
      exit_reason_(GameExitReason::Normal),
      is_game_over_(false) {}

template<typename Strategy>
GameExitReason Game<Strategy>::RunNewGame() {
    renderer_.PrintMessage(settings_.Describe());
    StartNewGame();
    return RunGameLoop();
}

template<typename Strategy>
GameExitReason Game<Strategy>::RunLoadedGame(const SaveData& save_data) {
    save_converter_.ApplySaveData(field_, robot_manager_, save_data, player_robot_);
    current_level_ = save_data.current_level;
    renderer_.PrintMessage(settings_.Describe());
    return RunGameLoop();
}

template<typename Strategy>
const std::string& Game<Strategy>::GetRequestedLoadFilename() const {
    return requested_load_filename_;
}

template<typename Strategy>
GameExitReason Game<Strategy>::RunGameLoop() {
    while (!is_game_over_) {
        TurnProcessor::Result result = turn_processor_.ProcessPlayerTurn(
            field_, robot_manager_, *player_robot_, renderer_, input_system_, settings_);
        if (result != TurnProcessor::Result::TurnCompleted) {
            HandleMenuRequest(result);
            continue;
        }
        if (!ResolveTurnOutcome()) continue;
        turn_processor_.ProcessBotTurns(robot_manager_, *player_robot_, field_);
        turn_processor_.ProcessTurnEnd(robot_manager_, *player_robot_, settings_);
        ResolveTurnOutcome();
    }
    return exit_reason_;
}

template<typename Strategy>
void Game<Strategy>::StartNewGame() {
    current_level_ = 1;
    player_robot_ = strategy_.GenerateLevel(current_level_, field_, robot_manager_,
                                            settings_.GetEnemyStrengthPercent());
    initial_ability_menu_.ChooseInitialAbility(*player_robot_, input_system_, renderer_);
    renderer_.PrintLevelStart(current_level_);
}

template<typename Strategy>
void Game<Strategy>::ProceedToNextLevel() {
    std::unique_ptr<Robot> carried_player =
        player_transfer_.Detach(robot_manager_, player_robot_,
                                settings_.HasModifier(GameModifier::KeepStatusesBetweenLevels));
    ++current_level_;
    Robot* generated_player = strategy_.GenerateLevel(
        current_level_, field_, robot_manager_, settings_.GetEnemyStrengthPercent());
    player_robot_ = player_transfer_.Attach(robot_manager_, std::move(carried_player),
                                            generated_player);
    renderer_.PrintLevelStart(current_level_);
}

template<typename Strategy>
bool Game<Strategy>::ResolveTurnOutcome() {
    if (CheckLoseCondition()) {
        renderer_.PrintLose();
        FinishGame(GameExitReason::Normal);
        return false;
    }
    if (!CheckWinCondition()) return true;
    if (strategy_.HasNextLevel(current_level_)) {
        ProceedToNextLevel();
    } else {
        renderer_.PrintWin();
        FinishGame(GameExitReason::Normal);
    }
    return false;
}

template<typename Strategy>
bool Game<Strategy>::CheckWinCondition() const {
    return robot_manager_.GetTeam(Team::Enemy).empty();
}

template<typename Strategy>
bool Game<Strategy>::CheckLoseCondition() const {
    return !player_robot_->IsAlive();
}

template<typename Strategy>
void Game<Strategy>::HandleMenuRequest(TurnProcessor::Result request) {
    switch (request) {
        case TurnProcessor::Result::MenuRequested: ShowInGameMenu(); break;
        case TurnProcessor::Result::SaveRequested: HandleSaveCommand(); break;
        case TurnProcessor::Result::LoadRequested: HandleLoadCommand(); break;
        case TurnProcessor::Result::TurnCompleted: break;
    }
}

template<typename Strategy>
void Game<Strategy>::ShowInGameMenu() {
    switch (in_game_menu_.Show(input_system_, renderer_)) {
        case InGameMenu::Choice::Continue: break;
        case InGameMenu::Choice::Save: HandleSaveCommand(); break;
        case InGameMenu::Choice::Load: HandleLoadCommand(); break;
        case InGameMenu::Choice::QuitToMain: FinishGame(GameExitReason::QuitToMain); break;
        case InGameMenu::Choice::QuitGame: FinishGame(GameExitReason::QuitGame); break;
    }
}

template<typename Strategy>
void Game<Strategy>::HandleSaveCommand() {
    std::string filename = save_load_handler_.RequestSaveFilename();
    if (filename.empty()) return;
    int total_levels = strategy_.HasLevelLimit() ? strategy_.GetLevelLimit() : 0;
    SaveData data = save_converter_.CollectSaveData(field_, robot_manager_, player_robot_,
                                                    strategy_.GetTypeName(), current_level_,
                                                    total_levels, settings_);
    save_load_handler_.Save(data, filename);
}

template<typename Strategy>
void Game<Strategy>::HandleLoadCommand() {
    std::string filename = save_load_handler_.RequestLoadFilename();
    if (filename.empty()) return;
    requested_load_filename_ = filename;
    FinishGame(GameExitReason::LoadRequested);
}

template<typename Strategy>
void Game<Strategy>::FinishGame(GameExitReason reason) {
    exit_reason_ = reason;
    is_game_over_ = true;
}

template class Game<RandomLevelStrategy>;
template class Game<EndlessLevelStrategy>;
template class Game<FixedLevelStrategy>;
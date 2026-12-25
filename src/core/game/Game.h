#ifndef GAME_H_
#define GAME_H_

#include <string>
#include "core/entities/robot/Robot.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"
#include "core/game/GameExitReason.h"
#include "core/game/PlayerTransfer.h"
#include "core/game/SaveLoadHandler.h"
#include "core/game/settings/GameSettings.h"
#include "core/game/utilities/TurnProcessor.h"
#include "core/input/InputSystem.h"
#include "core/menus/InGameMenu.h"
#include "core/menus/InitialAbilityMenu.h"
#include "core/save/SaveData.h"
#include "core/save/SaveDataConverter.h"
#include "core/save/SaveSystem.h"
#include "renderer/Renderer.h"

template<typename Strategy>
class Game {
public:
    Game(Strategy strategy, const GameSettings& settings, int field_width, int field_height,
         InputSystem& input_system, Renderer& renderer, const SaveSystem& save_system);
    GameExitReason RunNewGame();
    GameExitReason RunLoadedGame(const SaveData& save_data);
    const std::string& GetRequestedLoadFilename() const;

private:
    GameExitReason RunGameLoop();
    void StartNewGame();
    void ProceedToNextLevel();
    bool ResolveTurnOutcome();
    bool CheckWinCondition() const;
    bool CheckLoseCondition() const;
    void HandleMenuRequest(TurnProcessor::Result request);
    void ShowInGameMenu();
    void HandleSaveCommand();
    void HandleLoadCommand();
    void FinishGame(GameExitReason reason);

    Strategy strategy_;
    GameSettings settings_;
    Field field_;
    RobotManager robot_manager_;
    Robot* player_robot_;
    Renderer& renderer_;
    InputSystem& input_system_;
    TurnProcessor turn_processor_;
    InitialAbilityMenu initial_ability_menu_;
    InGameMenu in_game_menu_;
    SaveLoadHandler save_load_handler_;
    SaveDataConverter save_converter_;
    PlayerTransfer player_transfer_;
    std::string requested_load_filename_;
    int current_level_;
    GameExitReason exit_reason_;
    bool is_game_over_;
};

#endif
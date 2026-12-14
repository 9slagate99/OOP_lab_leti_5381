#include "core/game/Game.h"

#include <iostream>

Game::Game(int width, int height)
    : generator_(width, height),
      field_(generator_.GetField()),
      robot_manager_(generator_.GetRobotManager()),
      player_robot_(nullptr),
      renderer_(),
      turn_processor_(),
      ability_selector_(),
      is_game_over_(false) {

    generator_.GenerateImpassableCells();
    generator_.GenerateCellStatuses();
    generator_.InitializeRobots();
    generator_.AssignEnemyAbilities();

    player_robot_ = generator_.GetPlayerRobot();
    ability_selector_.ChooseInitialAbility(*player_robot_);
    UpdateVisibility();
}

void Game::Run() {
    while (!is_game_over_) {
        turn_processor_.ProcessPlayerTurn(field_, robot_manager_,
                                          *player_robot_, renderer_,
                                          is_game_over_);
        if (CheckWinCondition() || CheckLoseCondition()) break;

        UpdateVisibility();

        turn_processor_.ProcessBotTurns(robot_manager_, *player_robot_, field_);
        if (CheckWinCondition() || CheckLoseCondition()) break;

        turn_processor_.ProcessTurnEnd(robot_manager_);
    }

    if (CheckWinCondition()) {
        std::cout << "You win!\n";
    } else if (CheckLoseCondition()) {
        std::cout << "Your robot was destroyed. Game over.\n";
    } else {
        std::cout << "Game ended.\n";
    }
}

void Game::UpdateVisibility() {
    field_.DiscoverArea(player_robot_->GetPosition(),
                        player_robot_->GetStats().GetSightRange());
}

bool Game::CheckWinCondition() const {
    return robot_manager_.GetTeam(Team::Enemy).empty();
}

bool Game::CheckLoseCondition() const {
    return player_robot_ == nullptr || !player_robot_->IsAlive();
}
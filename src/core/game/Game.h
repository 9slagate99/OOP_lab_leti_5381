#ifndef GAME_H_
#define GAME_H_

#include "core/game/utilities/TurnProcessor.h"
#include "core/game/utilities/AbilitySelector.h"
#include "core/generator/Generator.h"
#include "renderer/Renderer.h"

class Game {
public:
    Game(int width, int height);
    void Run();

private:
    void UpdateVisibility();
    bool CheckWinCondition() const;
    bool CheckLoseCondition() const;

    Generator generator_;

    Field& field_;
    RobotManager& robot_manager_;
    Robot* player_robot_;

    Renderer renderer_;
    TurnProcessor turn_processor_;
    AbilitySelector ability_selector_;
    bool is_game_over_;
};

#endif
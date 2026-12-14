#ifndef TURN_PROCESSOR_H_
#define TURN_PROCESSOR_H_

#include "core/game/utilities/AbilityUser.h"
#include "core/game/utilities/BotAI.h"
#include "core/game/utilities/RankUpMenu.h"

class Field;
class Robot;
class RobotManager;
class Renderer;
class Position;

class TurnProcessor {
public:
    TurnProcessor();

    bool ProcessPlayerTurn(Field& field, RobotManager& manager,
                           Robot& player, Renderer& renderer,
                           bool& is_game_over);

    void ProcessBotTurns(RobotManager& manager, Robot& player, Field& field);
    void ProcessTurnEnd(RobotManager& manager);

private:
    bool ReadSingleCharCommand(char& out_command);
    Position GetRandomDirection() const;

    AbilityUser ability_user_;
    RankUpMenu rank_up_menu_;
    BotAI bot_ai_;
};

#endif
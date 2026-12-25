#ifndef TURN_PROCESSOR_H_
#define TURN_PROCESSOR_H_

#include "core/entities/statuses/StatusFactory.h"
#include "core/game/settings/GameSettings.h"
#include "core/game/utilities/AbilityCommandHandler.h"
#include "core/game/utilities/BotAI.h"
#include "core/input/CommandType.h"
#include "core/input/InputSystem.h"
#include "core/menus/RankUpMenu.h"

class Field;
class Robot;
class RobotManager;
class Renderer;
class Position;

class TurnProcessor {
public:
    enum class Result {
        TurnCompleted,
        MenuRequested,
        SaveRequested,
        LoadRequested
    };

    TurnProcessor();

    Result ProcessPlayerTurn(Field& field, RobotManager& manager, Robot& player,
                             Renderer& renderer, InputSystem& input_system,
                             const GameSettings& settings);
    void ProcessBotTurns(RobotManager& manager, Robot& player, Field& field);
    void ProcessTurnEnd(RobotManager& manager, Robot& player, const GameSettings& settings);

private:
    Position GetDirectionForCommand(CommandType type) const;
    Position GetRandomDirection() const;

    AbilityCommandHandler ability_handler_;
    RankUpMenu rank_up_menu_;
    BotAI bot_ai_;
    StatusFactory status_factory_;
};

#endif
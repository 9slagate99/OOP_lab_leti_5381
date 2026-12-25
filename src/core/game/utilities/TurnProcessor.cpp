#include "core/game/utilities/TurnProcessor.h"

#include <cstdlib>
#include <vector>

#include "core/entities/robot/Robot.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"
#include "core/geometry/Position.h"
#include "renderer/Renderer.h"

TurnProcessor::TurnProcessor()
    : ability_handler_(), rank_up_menu_(), bot_ai_(), status_factory_() {}

TurnProcessor::Result TurnProcessor::ProcessPlayerTurn(Field& field, RobotManager& manager,
                                                       Robot& player, Renderer& renderer,
                                                       InputSystem& input_system,
                                                       const GameSettings& settings) {
    const bool one_ability_per_turn = settings.HasModifier(GameModifier::OneAbilityPerTurn);
    const bool allow_upgrades = !settings.HasModifier(GameModifier::NoAbilityUpgrades);
    bool ability_used = false;
    while (true) {
        field.DiscoverArea(player.GetPosition(), player.GetStats().GetSightRange());
        renderer.Render(field, manager, player);
        renderer.PrintPrompt("Action: ");
        Command command = input_system.ReadCommand();

        switch (command.GetType()) {
            case CommandType::Quit:
                return Result::MenuRequested;
            case CommandType::SaveGame:
                return Result::SaveRequested;
            case CommandType::LoadGame:
                return Result::LoadRequested;
            case CommandType::EndTurn:
                return Result::TurnCompleted;
            case CommandType::CycleDisplay:
                renderer.CycleDisplayMode();
                break;
            case CommandType::UseAbility:
                if (one_ability_per_turn && ability_used) {
                    renderer.PrintMessage("Error: only one ability can be used per turn.");
                    break;
                }
                if (ability_handler_.Handle(player, command.GetAbilityIndex(), field, manager,
                                            input_system, renderer)) {
                    ability_used = true;
                }
                rank_up_menu_.ProcessPendingRankUps(player, input_system, renderer,
                                                    allow_upgrades);
                break;
            case CommandType::MoveUp:
            case CommandType::MoveDown:
            case CommandType::MoveLeft:
            case CommandType::MoveRight:
                if (manager.MoveRobot(player, GetDirectionForCommand(command.GetType()),
                                      field)) {
                    rank_up_menu_.ProcessPendingRankUps(player, input_system, renderer,
                                                        allow_upgrades);
                    return Result::TurnCompleted;
                }
                renderer.PrintMessage("Error: you cannot move there.");
                break;
            case CommandType::Invalid:
                renderer.PrintMessage("Error: unknown command.");
                break;
        }
    }
}

void TurnProcessor::ProcessBotTurns(RobotManager& manager, Robot& player, Field& field) {
    std::vector<Robot*> all_robots = manager.GetAllRobots();
    for (Robot* bot : all_robots) {
        if (bot == &player || !bot->IsAlive()) continue;

        bot_ai_.TryUseAbility(*bot, field, manager);

        if (bot->IsAlive()) {
            manager.MoveRobot(*bot, GetRandomDirection(), field);
        }
    }
}

void TurnProcessor::ProcessTurnEnd(RobotManager& manager, Robot& player,
                                   const GameSettings& settings) {
    for (Robot* robot : manager.GetAllRobots()) {
        if (robot->IsAlive()) robot->OnTurnEnd();
    }
    if (player.IsAlive() && settings.HasModifier(GameModifier::RandomStatusEachTurn)) {
        player.AddStatus(status_factory_.CreateRandom());
    }
}

Position TurnProcessor::GetDirectionForCommand(CommandType type) const {
    switch (type) {
        case CommandType::MoveUp: return Position(0, -1);
        case CommandType::MoveDown: return Position(0, 1);
        case CommandType::MoveLeft: return Position(-1, 0);
        case CommandType::MoveRight: return Position(1, 0);
        default: return Position(0, 0);
    }
}

Position TurnProcessor::GetRandomDirection() const {
    switch (std::rand() % 4) {
        case 0: return Position(0, -1);
        case 1: return Position(0, 1);
        case 2: return Position(-1, 0);
        default: return Position(1, 0);
    }
}
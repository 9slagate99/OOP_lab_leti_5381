#include "core/game/utilities/TurnProcessor.h"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "core/entities/robot/Robot.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"
#include "core/geometry/Position.h"
#include "renderer/Renderer.h"

TurnProcessor::TurnProcessor()
    : ability_user_(), rank_up_menu_(), bot_ai_() {}

bool TurnProcessor::ProcessPlayerTurn(Field& field, RobotManager& manager,
                                      Robot& player, Renderer& renderer,
                                      bool& is_game_over) {
    bool turn_ended = false;
    while (!turn_ended && !is_game_over) {
        renderer.Render(field, manager, player);
        std::cout << "Action (w/a/s/d: move, 1-4: ability, r: display mode, e: end turn, q: quit): ";

        char input = 0;
        while (!ReadSingleCharCommand(input)) {
            if (std::cin.eof()) {
                is_game_over = true;
                return false;
            }
            std::cout << "Action (w/a/s/d: move, 1-4: ability, r: display mode, e: end turn, q: quit): ";
        }

        if (input == 'q') {
            is_game_over = true;
            return false;
        }
        if (input == 'e') {
            turn_ended = true;
            continue;
        }
        if (input == 'r') {
            renderer.CycleDisplayMode();
            continue;
        }

        if (input >= '1' && input <= '4') {
            std::size_t ability_index = static_cast<std::size_t>(input - '1');
            ability_user_.TryUseAbility(player, ability_index, field, manager);
            rank_up_menu_.ProcessPendingRankUps(player);
            continue;
        }

        Position direction(0, 0);
        switch (input) {
            case 'w': direction = Position(0, -1); break;
            case 's': direction = Position(0, 1); break;
            case 'a': direction = Position(-1, 0); break;
            case 'd': direction = Position(1, 0); break;
            default:
                std::cout << "Error: unknown command '" << input << "'.\n";
                continue;
        }

        manager.MoveRobot(player, direction, field);
        rank_up_menu_.ProcessPendingRankUps(player);
        turn_ended = true;
    }
    return true;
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

void TurnProcessor::ProcessTurnEnd(RobotManager& manager) {
    for (Robot* robot : manager.GetAllRobots()) {
        if (robot->IsAlive()) {
            robot->OnTurnEnd();
        }
    }
}

bool TurnProcessor::ReadSingleCharCommand(char& out_command) {
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }
    if (line.size() != 1) {
        std::cout << "Error: expected exactly one character, got "
                  << line.size() << ".\n";
        return false;
    }
    out_command = line[0];
    return true;
}

Position TurnProcessor::GetRandomDirection() const {
    switch (std::rand() % 4) {
        case 0: return Position(0, -1);
        case 1: return Position(0, 1);
        case 2: return Position(-1, 0);
        default: return Position(1, 0);
    }
}
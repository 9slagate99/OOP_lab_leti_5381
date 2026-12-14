#ifndef BOT_AI_H_
#define BOT_AI_H_

#include <cstddef>

class Robot;
class Field;
class RobotManager;
class Position;

class BotAI {
public:
    void TryUseAbility(Robot& bot, Field& field, RobotManager& manager);

private:
    static const int kAbilityUseChancePercent = 10;
    static const int kTeleportAttempts = 20;
    static const int kTeleportRadius = 5;

    bool TryUseTargetlessAbility(Robot& bot, std::size_t ability_index,
                                 Field& field, RobotManager& manager);
    bool TryUseTargetedAbility(Robot& bot, std::size_t ability_index,
                               Field& field, RobotManager& manager);
    Position GenerateRandomOffset() const;
};

#endif
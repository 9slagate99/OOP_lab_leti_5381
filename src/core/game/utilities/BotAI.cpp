#include "core/game/utilities/BotAI.h"

#include <cstdlib>
#include <utility>
#include <vector>

#include "core/entities/robot/Robot.h"
#include "core/entities/robot/abilities/Ability.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"
#include "core/geometry/Position.h"

void BotAI::TryUseAbility(Robot& bot, Field& field, RobotManager& manager) {
    if (std::rand() % 100 >= kAbilityUseChancePercent) {
        return;
    }

    const auto& abilities = bot.GetAbilities();
    if (abilities.empty()) return;

    std::vector<std::size_t> indices;
    indices.reserve(abilities.size());
    for (std::size_t i = 0; i < abilities.size(); ++i) {
        indices.push_back(i);
    }

    for (std::size_t i = indices.size(); i > 1; --i) {
        std::size_t j = std::rand() % i;
        std::swap(indices[i - 1], indices[j]);
    }

    for (std::size_t idx : indices) {
        if (!abilities[idx]->CanUse(bot)) continue;

        bool success = false;
        if (abilities[idx]->RequiresTarget()) {
            success = TryUseTargetedAbility(bot, idx, field, manager);
        } else {
            success = TryUseTargetlessAbility(bot, idx, field, manager);
        }

        if (success) return;
    }
}

bool BotAI::TryUseTargetlessAbility(Robot& bot, std::size_t ability_index,
                                    Field& field, RobotManager& manager) {
    Position self = bot.GetPosition();
    return bot.UseAbility(ability_index, self, field, manager);
}

bool BotAI::TryUseTargetedAbility(Robot& bot, std::size_t ability_index,
                                  Field& field, RobotManager& manager) {
    const auto& ability = bot.GetAbilities()[ability_index];
    for (int attempt = 0; attempt < kTeleportAttempts; ++attempt) {
        Position target = GenerateRandomOffset();
        if (ability->IsValidTarget(bot, target, field, manager)) {
            return bot.UseAbility(ability_index, target, field, manager);
        }
    }
    return false;
}

Position BotAI::GenerateRandomOffset() const {
    int dx = (std::rand() % (2 * kTeleportRadius + 1)) - kTeleportRadius;
    int dy = (std::rand() % (2 * kTeleportRadius + 1)) - kTeleportRadius;
    return Position(dx, dy);
}
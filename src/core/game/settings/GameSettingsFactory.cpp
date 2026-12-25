#include "core/game/settings/GameSettingsFactory.h"
#include <cstdlib>
#include <set>
#include <utility>

GameSettings GameSettingsFactory::Create(Difficulty difficulty) const {
    std::vector<int> pool;
    for (int i = 0; i < kModifierCount; ++i) pool.push_back(i);
    for (std::size_t i = pool.size(); i > 1; --i) {
        std::size_t j = std::rand() % i;
        std::swap(pool[i - 1], pool[j]);
    }
    std::set<GameModifier> modifiers;
    for (int i = 0; i < GetModifierCount(difficulty); ++i) {
        modifiers.insert(static_cast<GameModifier>(pool[i]));
    }
    return GameSettings(difficulty, modifiers);
}

bool GameSettingsFactory::TryRestore(int difficulty_value,
                                     const std::vector<int>& modifier_values,
                                     GameSettings& out_settings) const {
    if (difficulty_value < 0 || difficulty_value >= kDifficultyCount) {
        return false;
    }
    std::set<GameModifier> modifiers;
    for (int value : modifier_values) {
        if (value < 0 || value >= kModifierCount) return false;
        if (!modifiers.insert(static_cast<GameModifier>(value)).second) {
            return false;
        }
    }
    out_settings = GameSettings(static_cast<Difficulty>(difficulty_value), modifiers);
    return true;
}


int GameSettingsFactory::GetModifierCount(Difficulty difficulty) const {
    switch (difficulty) {
        case Difficulty::Easy: return kEasyModifierCount;
        case Difficulty::Hard: return kHardModifierCount;
        default: return kNormalModifierCount;
    }
}
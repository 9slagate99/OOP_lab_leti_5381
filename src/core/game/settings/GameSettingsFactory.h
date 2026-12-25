#ifndef GAME_SETTINGS_FACTORY_H_
#define GAME_SETTINGS_FACTORY_H_

#include <vector>
#include "core/game/settings/Difficulty.h"
#include "core/game/settings/GameSettings.h"

class GameSettingsFactory {
public:
    GameSettings Create(Difficulty difficulty) const;
    bool TryRestore(int difficulty_value, const std::vector<int>& modifier_values,
                    GameSettings& out_settings) const;

private:
    static const int kDifficultyCount = 3;
    static const int kModifierCount = 4;
    static const int kEasyModifierCount = 0;
    static const int kNormalModifierCount = 1;
    static const int kHardModifierCount = 2;

    int GetModifierCount(Difficulty difficulty) const;
};

#endif
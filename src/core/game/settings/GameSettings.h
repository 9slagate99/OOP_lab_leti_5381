#ifndef GAME_SETTINGS_H_
#define GAME_SETTINGS_H_

#include <set>
#include <string>
#include <vector>
#include "core/game/settings/Difficulty.h"
#include "core/game/settings/GameModifier.h"

class GameSettings {
public:
    GameSettings();
    GameSettings(Difficulty difficulty, const std::set<GameModifier>& modifiers);

    Difficulty GetDifficulty() const;
    bool HasModifier(GameModifier modifier) const;
    int GetEnemyStrengthPercent() const;
    int GetDifficultySaveValue() const;
    std::vector<int> GetModifierSaveValues() const;
    std::string Describe() const;

private:
    static const int kEasyStrengthPercent = 75;
    static const int kNormalStrengthPercent = 100;
    static const int kHardStrengthPercent = 150;

    std::string GetDifficultyName() const;
    std::string GetModifierName(GameModifier modifier) const;

    Difficulty difficulty_;
    std::set<GameModifier> modifiers_;
};

#endif
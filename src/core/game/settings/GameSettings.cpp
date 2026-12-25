#include "core/game/settings/GameSettings.h"

GameSettings::GameSettings() : difficulty_(Difficulty::Normal), modifiers_() {}

GameSettings::GameSettings(Difficulty difficulty, const std::set<GameModifier>& modifiers)
    : difficulty_(difficulty),
      modifiers_(modifiers) {}

Difficulty GameSettings::GetDifficulty() const { return difficulty_; }

bool GameSettings::HasModifier(GameModifier modifier) const {
    return modifiers_.count(modifier) > 0;
}

int GameSettings::GetEnemyStrengthPercent() const {
    switch (difficulty_) {
        case Difficulty::Easy: return kEasyStrengthPercent;
        case Difficulty::Hard: return kHardStrengthPercent;
        default: return kNormalStrengthPercent;
    }
}


int GameSettings::GetDifficultySaveValue() const {
    return static_cast<int>(difficulty_);
}

std::vector<int> GameSettings::GetModifierSaveValues() const {
    std::vector<int> values;
    for (GameModifier modifier : modifiers_) {
        values.push_back(static_cast<int>(modifier));
    }
    return values;
}

std::string GameSettings::Describe() const {
    std::string description = "Difficulty: " + GetDifficultyName() + ". Modifiers: ";
    if (modifiers_.empty()) {
        return description + "none.";
    }
    bool first = true;
    for (GameModifier modifier : modifiers_) {
        if (!first) description += "; ";
        description += GetModifierName(modifier);
        first = false;
    }
    return description + ".";
}

std::string GameSettings::GetDifficultyName() const {
    switch (difficulty_) {
        case Difficulty::Easy: return "Easy";
        case Difficulty::Hard: return "Hard";
        default: return "Normal";
    }
}

std::string GameSettings::GetModifierName(GameModifier modifier) const {
    switch (modifier) {
        case GameModifier::OneAbilityPerTurn: return "only one ability per turn";
        case GameModifier::RandomStatusEachTurn: return "random status every turn";
        case GameModifier::KeepStatusesBetweenLevels: return "statuses persist between levels";
        case GameModifier::NoAbilityUpgrades: return "no ability upgrades on rank up";
    }
    return "";
}
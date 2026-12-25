#include "core/generator/EnemyStrengthScaler.h"

int EnemyStrengthScaler::Scale(int value, int percent) const {
    int scaled = value * percent / 100;
    return scaled < 1 ? 1 : scaled;
}
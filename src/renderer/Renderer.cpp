#include "renderer/Renderer.h"

#include <iostream>

Renderer::Renderer(std::ostream& output)
    : display_mode_(DisplayMode::Standard), output_(output) {}

void Renderer::Render(const Field& field, const RobotManager& robots,
                      const Robot& player) const {
    output_ << " ";
    for (int x = 0; x < field.GetWidth(); ++x) {
        output_ << FormatLabel(x + 1, 3);
    }
    output_ << '\n';
    for (int y = 0; y < field.GetHeight(); ++y) {
        output_ << FormatLabel(y + 1, 2) << ' ';
        for (int x = 0; x < field.GetWidth(); ++x) {
            Position pos(x, y);
            std::string color = GetColorCode(field, robots, pos, player);
            output_ << color << GetCellSymbol(field, robots, pos, player)
                    << GetResetCode() << "  ";
        }
        output_ << '\n';
    }

    const Stats& stats = player.GetStats();
    output_ << "HP: " << stats.GetHealth() << '/' << stats.GetMaxHealth();
    int shield_value = player.GetTotalShieldValue();
    if (shield_value > 0) {
        output_ << " (+" << shield_value << " shield)";
    }
    output_ << "  EN: " << stats.GetEnergy() << '/' << stats.GetMaxEnergy()
            << "  ATK: " << stats.GetAttack()
            << "  Rank: " << stats.GetRank()
            << "  EXP: " << stats.GetExperience()
            << '/' << stats.GetNeededRankExp()
            << "  Sight: " << stats.GetSightRange()
            << '\n';
    const auto& abilities = player.GetAbilities();
    if (!abilities.empty()) {
        output_ << "Abilities:\n";
        for (std::size_t i = 0; i < abilities.size(); ++i) {
            output_ << "  " << (i + 1) << ") " << abilities[i]->GetName()
                    << " [" << abilities[i]->GetDescription() << "]\n";
        }
    }

    const auto& statuses = player.GetStatuses();
    if (!statuses.empty()) {
        output_ << "Statuses: ";
        for (std::size_t i = 0; i < statuses.size(); ++i) {
            output_ << statuses[i]->GetName();
            if (i + 1 < statuses.size()) output_ << ", ";
        }
        output_ << '\n';
    }
    output_ << "Display mode: ";
    switch (display_mode_) {
        case DisplayMode::Standard: output_ << "Standard"; break;
        case DisplayMode::HighlightEnemies: output_ << "Highlight Enemies"; break;
        case DisplayMode::HighlightImpassable: output_ << "Highlight Impassable"; break;
        case DisplayMode::HighlightStatuses: output_ << "Highlight Statuses"; break;
    }
    output_ << '\n';
}

char Renderer::GetCellSymbol(const Field& field, const RobotManager& robots,
                             Position position, const Robot& player) const {
    int sight_range = player.GetStats().GetSightRange();
    bool in_sight = field.IsInSight(player.GetPosition(), position, sight_range);
    const Cell& cell = field.GetCell(position);

    if (in_sight) {
        const Robot* robot = robots.FindRobotAt(position);
        if (robot != nullptr) {
            if (robot == &player) return 'P';
            return robot->GetTeam() == Team::Enemy ? 'E' : 'A';
        }
    }
    if (in_sight || cell.IsDiscovered()) return GetTerrainSymbol(cell);
    return '?';
}

char Renderer::GetTerrainSymbol(const Cell& cell) const {
    int status_count = cell.GetStatusCount();
    if (status_count >= 2) return '2';
    if (status_count == 1) return '1';
    return cell.IsPassable() ? '.' : '#';
}

std::string Renderer::FormatLabel(int value, int width) const {
    std::string label = std::to_string(value);
    if (static_cast<int>(label.size()) < width) {
        label.insert(0, width - label.size(), ' ');
    }
    return label;
}

std::string Renderer::GetColorCode(const Field& field, const RobotManager& robots,
                                   Position position, const Robot& player) const {
    int sight_range = player.GetStats().GetSightRange();
    bool in_sight = field.IsInSight(player.GetPosition(), position, sight_range);
    const Cell& cell = field.GetCell(position);

    switch (display_mode_) {
        case DisplayMode::HighlightEnemies: {
            if (in_sight) {
                const Robot* robot = robots.FindRobotAt(position);
                if (robot != nullptr && robot->GetTeam() == Team::Enemy) {
                    return "\033[31m";
                }
            }
            break;
        }
        case DisplayMode::HighlightImpassable: {
            if ((in_sight || cell.IsDiscovered()) && !cell.IsPassable()) {
                return "\033[33m";
            }
            break;
        }
        case DisplayMode::HighlightStatuses: {
            if ((in_sight || cell.IsDiscovered()) && cell.GetStatusCount() > 0) {
                return "\033[34m";
            }
            break;
        }
        case DisplayMode::Standard:
        default:
            break;
    }
    return "";
}

std::string Renderer::GetResetCode() const {
    return "\033[0m";
}

void Renderer::CycleDisplayMode() {
    switch (display_mode_) {
        case DisplayMode::Standard:
            display_mode_ = DisplayMode::HighlightEnemies;
            break;
        case DisplayMode::HighlightEnemies:
            display_mode_ = DisplayMode::HighlightImpassable;
            break;
        case DisplayMode::HighlightImpassable:
            display_mode_ = DisplayMode::HighlightStatuses;
            break;
        case DisplayMode::HighlightStatuses:
            display_mode_ = DisplayMode::Standard;
            break;
    }
}

DisplayMode Renderer::GetDisplayMode() const {
    return display_mode_;
}

void Renderer::PrintMessage(const std::string& message) const {
    output_ << message << "\n";
}

void Renderer::PrintLevelStart(int level) const {
    output_ << "Level " << level << " started!\n";
}

void Renderer::PrintWin() const {
    output_ << "You won the game!\n";
}

void Renderer::PrintLose() const {
    output_ << "Your robot was destroyed. Game over.\n";
}

void Renderer::PrintSaveSuccess(const std::string& filename) const {
    output_ << "Game saved to '" << filename << "'.\n";
}

void Renderer::PrintSaveFailure() const {
    output_ << "Failed to save game.\n";
}

void Renderer::PrintLoadSuccess(const std::string& filename) const {
    output_ << "Game loaded from '" << filename << "'.\n";
}

void Renderer::PrintLoadFailure(const std::string& error) const {
    output_ << "Failed to load game: " << error << ". State unchanged.\n";
}

void Renderer::PrintWarning(const std::string& warning) const {
    output_ << "Warning: " << warning << "\n";
}

void Renderer::PrintGoodbye() const {
    output_ << "Goodbye!\n";
}

void Renderer::PrintPrompt(const std::string& prompt) const {
    output_ << prompt;
}
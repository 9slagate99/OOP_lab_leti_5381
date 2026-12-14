#include "renderer/Renderer.h"

#include <iostream>

Renderer::Renderer() : display_mode_(DisplayMode::Standard) {}

void Renderer::Render(const Field& field, const RobotManager& robots,
                      const Robot& player) const {
    for (int y = 0; y < field.GetHeight(); ++y) {
        for (int x = 0; x < field.GetWidth(); ++x) {
            Position pos(x, y);
            std::string color = GetColorCode(field, robots, pos, player);
            std::cout << color << GetCellSymbol(field, robots, pos, player) << GetResetCode() << ' ';
        }
        std::cout << '\n';
    }

    const Stats& stats = player.GetStats();
    std::cout << "HP: " << stats.GetHealth() << '/' << stats.GetMaxHealth();
    int shield_value = player.GetTotalShieldValue();
    if (shield_value > 0) {
        std::cout << " (+" << shield_value << " shield)";
    }
    std::cout << "  EN: " << stats.GetEnergy() << '/' << stats.GetMaxEnergy()
              << "  ATK: " << stats.GetAttack()
              << "  Rank: " << stats.GetRank()
              << "  EXP: " << stats.GetExperience()
              << '/' << stats.GetNeededRankExp()
              << "  Sight: " << stats.GetSightRange()
              << '\n';

    const auto& abilities = player.GetAbilities();
    if (!abilities.empty()) {
        std::cout << "Abilities:\n";
        for (std::size_t i = 0; i < abilities.size(); ++i) {
            std::cout << "  " << (i + 1) << ") " << abilities[i]->GetName()
                      << " [" << abilities[i]->GetDescription() << "]\n";
        }
    }

    const auto& statuses = player.GetStatuses();
    if (!statuses.empty()) {
        std::cout << "Statuses: ";
        for (std::size_t i = 0; i < statuses.size(); ++i) {
            std::cout << statuses[i]->GetName();
            if (i + 1 < statuses.size()) std::cout << ", ";
        }
        std::cout << '\n';
    }

    std::cout << "Display mode: ";
    switch (display_mode_) {
        case DisplayMode::Standard: std::cout << "Standard"; break;
        case DisplayMode::HighlightEnemies: std::cout << "Highlight Enemies"; break;
        case DisplayMode::HighlightImpassable: std::cout << "Highlight Impassable"; break;
        case DisplayMode::HighlightStatuses: std::cout << "Highlight Statuses"; break;
    }
    std::cout << " (press 'r' to change)\n";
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
        int status_count = cell.GetStatusCount();
        if (status_count >= 2) return '2';
        if (status_count == 1) return '1';
        return cell.IsPassable() ? '.' : '#';
    } else if (cell.IsDiscovered()) {
        int status_count = cell.GetStatusCount();
        if (status_count >= 2) return '2';
        if (status_count == 1) return '1';
        return cell.IsPassable() ? '.' : '#';
    } else {
        return '?';
    }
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
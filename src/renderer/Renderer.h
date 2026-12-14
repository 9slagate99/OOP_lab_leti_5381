#ifndef RENDERER_H_
#define RENDERER_H_

#include "core/entities/robot/Robot.h"
#include "core/entities/robot/robot_manager/RobotManager.h"
#include "core/field/Field.h"

enum class DisplayMode {
    Standard,
    HighlightEnemies,
    HighlightImpassable,
    HighlightStatuses
};

class Renderer {
public:
    Renderer();

    void Render(const Field& field, const RobotManager& robots,
                const Robot& player) const;
    void CycleDisplayMode();
    DisplayMode GetDisplayMode() const;

private:
    char GetCellSymbol(const Field& field, const RobotManager& robots,
                       Position position, const Robot& player) const;
    std::string GetColorCode(const Field& field, const RobotManager& robots,
                             Position position, const Robot& player) const;
    std::string GetResetCode() const;

    DisplayMode display_mode_;
};

#endif
#ifndef RENDERER_H_
#define RENDERER_H_

#include <iosfwd>
#include <string>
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
    explicit Renderer(std::ostream& output);
    void Render(const Field& field, const RobotManager& robots,
                const Robot& player) const;
    void CycleDisplayMode();
    DisplayMode GetDisplayMode() const;

    void PrintMessage(const std::string& message) const;
    void PrintLevelStart(int level) const;
    void PrintWin() const;
    void PrintLose() const;
    void PrintSaveSuccess(const std::string& filename) const;
    void PrintSaveFailure() const;
    void PrintLoadSuccess(const std::string& filename) const;
    void PrintLoadFailure(const std::string& error) const;
    void PrintWarning(const std::string& warning) const;
    void PrintGoodbye() const;
    void PrintPrompt(const std::string& prompt) const;

private:
    char GetCellSymbol(const Field& field, const RobotManager& robots,
                       Position position, const Robot& player) const;
    char GetTerrainSymbol(const Cell& cell) const;
    std::string FormatLabel(int value, int width) const;
    std::string GetColorCode(const Field& field, const RobotManager& robots,
                             Position position, const Robot& player) const;
    std::string GetResetCode() const;

    DisplayMode display_mode_;
    std::ostream& output_;
};

#endif
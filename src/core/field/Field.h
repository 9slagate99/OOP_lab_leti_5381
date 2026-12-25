#ifndef FIELD_H_
#define FIELD_H_

#include <vector>
#include "core/field/Cell/Cell.h"
#include "core/geometry/Position.h"

class Field {
public:
    static const int kMinSize = 5;
    static const int kMaxSize = 20;

    Field(int width, int height);

    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }

    bool IsValidPosition(Position position) const;
    bool IsPassable(Position position) const;
    Cell& GetCell(Position position);
    const Cell& GetCell(Position position) const;
    void SetImpassable(Position position);

    bool IsInSight(Position center, Position target, int radius) const;
    void DiscoverArea(Position center, int radius);

    void Reset(int width, int height);

private:
    void InitializeGrid();
    int width_;
    int height_;
    std::vector<std::vector<Cell>> grid_;
};

#endif
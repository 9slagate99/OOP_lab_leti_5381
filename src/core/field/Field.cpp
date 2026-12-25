#include "core/field/Field.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

Field::Field(int width, int height)
    : width_(width),
      height_(height) {
    if (width < kMinSize || width > kMaxSize ||
        height < kMinSize || height > kMaxSize) {
        throw std::invalid_argument("Field size out of bounds");
    }
    InitializeGrid();
}

void Field::InitializeGrid() {
    grid_.clear();
    grid_.resize(width_);
    for (auto& row : grid_) {
        row.resize(height_);
    }
}

bool Field::IsValidPosition(Position position) const {
    return position.GetX() >= 0 && position.GetX() < width_ &&
           position.GetY() >= 0 && position.GetY() < height_;
}

bool Field::IsPassable(Position position) const {
    if (!IsValidPosition(position)) return false;
    return grid_[position.GetX()][position.GetY()].IsPassable();
}

Cell& Field::GetCell(Position position) {
    if (!IsValidPosition(position)) {
        throw std::out_of_range("Position is out of field bounds");
    }
    return grid_[position.GetX()][position.GetY()];
}

const Cell& Field::GetCell(Position position) const {
    if (!IsValidPosition(position)) {
        throw std::out_of_range("Position is out of field bounds");
    }
    return grid_[position.GetX()][position.GetY()];
}

void Field::SetImpassable(Position position) {
    if (IsValidPosition(position)) {
        grid_[position.GetX()][position.GetY()] = Cell(false);
    }
}

bool Field::IsInSight(Position center, Position target, int radius) const {
    int dx = std::abs(center.GetX() - target.GetX());
    int dy = std::abs(center.GetY() - target.GetY());
    return std::max(dx, dy) <= radius;
}

void Field::DiscoverArea(Position center, int radius) {
    int min_x = std::max(0, center.GetX() - radius);
    int max_x = std::min(width_ - 1, center.GetX() + radius);
    int min_y = std::max(0, center.GetY() - radius);
    int max_y = std::min(height_ - 1, center.GetY() + radius);

    for (int x = min_x; x <= max_x; ++x) {
        for (int y = min_y; y <= max_y; ++y) {
            grid_[x][y].Discover();
        }
    }
}

void Field::Reset(int width, int height) {
    if (width < kMinSize || width > kMaxSize ||
        height < kMinSize || height > kMaxSize) {
        throw std::invalid_argument("Field size out of bounds");
    }
    width_ = width;
    height_ = height;
    InitializeGrid();
}
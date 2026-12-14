#ifndef POSITION_H_
#define POSITION_H_

class Position {
public:
    Position(int x, int y) : x_(x), y_(y) {}

    int GetX() const { return x_; }
    int GetY() const { return y_; }
    
    bool operator==(const Position& other) const {
        return x_ == other.x_ && y_ == other.y_;
    }

    bool operator!=(const Position& other) const {
        return !(*this == other);
    }

private:
    int x_;
    int y_;
};

#endif
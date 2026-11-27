#ifndef POSITION_H
#define POSITION_H

#include <cstdlib>

class Position
{
public:
    int x;
    int y;

    Position() : x(0), y(0) {}
    Position(int x, int y) : x(x), y(y) {}

    bool operator==(const Position& other) const
    {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Position& other) const
    {
        return !(*this == other);
    }

    bool isAdjacent(const Position& other) const
    {
        return std::abs(x - other.x) + std::abs(y - other.y) <= 1;
    }
};

#endif /* POSITION_H */

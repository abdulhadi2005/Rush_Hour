#ifndef CAR_H
#define CAR_H

#include "Position.h"
#include "Cell.h"

class Car
{
public:
    static const int FUEL_CONSUMED_PER_MOVE = 1;
    static const int FUEL_RATE = 1;
    static const int MAX_FUEL = 100;

    enum MoveResult {
        MOVED,
        BLOCKED_WALL,
        HIT_TREE,
        HIT_BOX,
        NO_FUEL
    };

private:
    Position cellPos;
    float* color;
    Cell (*grid)[20];
    int fuel;
    int currentDir; // 0=up, 1=down, 2=left, 3=right

public:
    Car(Cell (*grid)[20], int fuel);
    void setColor(float* color);
    float* getColor() const;
    void setCellPosition(const Position& pos);
    Position getCellPosition() const;
    void setFuel(int fuel);

    MoveResult moveUp();
    MoveResult moveDown();
    MoveResult moveLeft();
    MoveResult moveRight();
    MoveResult moveBy(int dx, int dy);
    void moveRandom();

    void refuel(int amount);
    void consumeFuel();
    bool canMove() const;
    int getFuel() const;
    void draw() const;
};

#endif /* CAR_H */

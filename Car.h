#ifndef CAR_H
#define CAR_H

#include "Position.h"
#include "Cell.h"

class Car
{
static const int FUEL_CONSUMED_PER_MOVE = 1;
static const int FUEL_RATE = 1;

private:
    Position position;
    float* color;
    Cell (*grid)[20];
    int fuel;

public:
    Car(Cell (*grid)[20], int fuel);
    void setColor(float* color);
    void moveUp();
    void moveDown();
    void moveLeft();
    void moveRight();
    void moveRandom();
    void refuel(int amount);
    void consumeFuel();
    bool canMove();
    int getFuel();
    void draw();
};

#endif /* CAR_H */
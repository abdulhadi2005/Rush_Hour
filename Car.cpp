#include "Car.h"
#include "Board.h"
#include "util.h"

Car::Car(Cell (*grid)[Board::COLUMNS], int fuel)
{
    position = Board::cellToPixel(Position(0, 0));
    this->grid = grid;
    this->fuel= fuel;
    color = colors[BLACK];
}

void Car::setColor(float* color)
{
    this->color = color;
}

void Car::moveUp()
{
    Position cellPosition = Board::pixelToCell(position);
    if (cellPosition.y + 1 >= Board::ROWS || !grid[cellPosition.y + 1][cellPosition.x].isRoad())
    {
        return;
    }
    else if (!canMove())
    {
        return;
    }
    position.y += Board::CELL_LENGTH;
    consumeFuel();
}

void Car::moveDown()
{
    Position cellPosition = Board::pixelToCell(position);
    if (cellPosition.y - 1 < 0 || !grid[cellPosition.y - 1][cellPosition.x].isRoad())
    {
        return;
    }
    else if (!canMove())
    {
        return;
    }
    position.y -= Board::CELL_LENGTH;
    consumeFuel();
}

void Car::moveLeft()
{
    Position cellPosition = Board::pixelToCell(position);
    if (cellPosition.x - 1 < 0 || !grid[cellPosition.y][cellPosition.x - 1].isRoad())
    {
        return;
    }
    else if (!canMove())
    {
        return;
    }
    position.x -= Board::CELL_LENGTH;
    consumeFuel();
}

void Car::moveRight()
{
    Position cellPosition = Board::pixelToCell(position);
    if (cellPosition.x + 1 >= Board::COLUMNS || !grid[cellPosition.y][cellPosition.x + 1].isRoad())
    {
        return;
    }
    else if (!canMove())
    {
        return;
    }
    position.x += Board::CELL_LENGTH;
    consumeFuel();
}

void Car::moveRandom()
{
    int direction = GetRandInRange(1, 4);
    if (direction == 1)
    {
        moveUp();
    }
    else if (direction == 2)
    {
        moveDown();
    }
    else if (direction == 3)
    {
        moveLeft();
    }
    else if (direction == 4)
    {
        moveRight();
    }
}

void Car::refuel(int amount)
{
    fuel += amount / FUEL_RATE;
}

void Car::consumeFuel()
{
    if (fuel >= FUEL_CONSUMED_PER_MOVE)
    {
        fuel -= FUEL_CONSUMED_PER_MOVE;
    }
}

bool Car::canMove()
{
    return fuel > FUEL_CONSUMED_PER_MOVE;
}

int Car::getFuel()
{
    return fuel;
}


void Car::draw()
{
    DrawSquare(position.x + 20, position.y + 35, 20, color);
    DrawSquare(position.x + 10, position.y + 20, 22, color);
    DrawSquare(position.x + 20, position.y + 20, 22, color);
    DrawSquare(position.x + 30, position.y + 20, 22, color);

    DrawCircle(position.x + 20, position.y + 12, 8, colors[BLACK]);
    DrawCircle(position.x + 20 + 20, position.y + 12, 8, colors[BLACK]);

    // DrawRoundRect(position.x, position.y, 40, 60, colors[LIGHT_BLUE], 10);
    // DrawRoundRect(position.x + 8, position.y + 30, 40 - 16, 10, colors[LIGHT_BLUE], 6);
    // DrawRoundRect(position.x + 6, position.y + 3, 40 - 12, 4, colors[BLACK], 2);
    // DrawCircle(position.x + 6, position.y + 52, 3, colors[YELLOW]);
    // DrawCircle(position.x + 40 - 6, position.y + 52, 3, colors[YELLOW]);
    // DrawCircle(position.x + 6, position.y + 6, 3, colors[RED]);
    // DrawCircle(position.x + 40 - 6, position.y + 6, 3, colors[RED]);
    // DrawRoundRect(position.x - 4, position.y + 10, 6, 14, colors[BLACK], 3);
    // DrawRoundRect(position.x + 7 + 40 - 8, position.y + 10, 6, 14, colors[BLACK], 3);
    // DrawRoundRect(position.x - 4, position.y + 36, 6, 14, colors[BLACK], 3);
    // DrawRoundRect(position.x + 7 + 40 - 8, position.y + 36, 6, 14, colors[BLACK], 3);
}


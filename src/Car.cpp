#include "Car.h"
#include "Board.h"
#include "util.h"

Car::Car(Cell (*grid)[Board::COLUMNS], int fuel)
    : cellPos(0, Board::ROWS - 1), color(colors[BLACK]), grid(grid), fuel(fuel), currentDir(3)
{
}

void Car::setColor(float* color)
{
    this->color = color;
}

float* Car::getColor() const
{
    return color;
}

void Car::setCellPosition(const Position& pos)
{
    cellPos = pos;
}

Position Car::getCellPosition() const
{
    return cellPos;
}

void Car::setFuel(int fuel)
{
    this->fuel = (fuel > MAX_FUEL) ? MAX_FUEL : (fuel < 0 ? 0 : fuel);
}

Car::MoveResult Car::moveBy(int dx, int dy)
{
    if (!canMove())
    {
        return NO_FUEL;
    }

    int nx = cellPos.x + dx;
    int ny = cellPos.y + dy;

    if (nx < 0 || nx >= Board::COLUMNS || ny < 0 || ny >= Board::ROWS)
    {
        return BLOCKED_WALL;
    }

    const Cell& target = grid[ny][nx];
    if (target.getType() == Cell::TREE)
    {
        return HIT_TREE;
    }
    if (target.getType() == Cell::BOX)
    {
        return HIT_BOX;
    }
    if (!target.isDriveable())
    {
        return BLOCKED_WALL;
    }

    cellPos.x = nx;
    cellPos.y = ny;
    consumeFuel();
    return MOVED;
}

Car::MoveResult Car::moveUp()    { return moveBy(0, 1); }
Car::MoveResult Car::moveDown()  { return moveBy(0, -1); }
Car::MoveResult Car::moveLeft()  { return moveBy(-1, 0); }
Car::MoveResult Car::moveRight() { return moveBy(1, 0); }

void Car::moveRandom()
{
    const int dx[4] = { 0, 0, -1, 1 };
    const int dy[4] = { 1, -1, 0, 0 };

    // Prefer continuing in current direction to look like traffic
    if (GetRandInRange(1, 10) <= 7)
    {
        int nx = cellPos.x + dx[currentDir];
        int ny = cellPos.y + dy[currentDir];
        if (nx >= 0 && nx < Board::COLUMNS && ny >= 0 && ny < Board::ROWS && grid[ny][nx].isDriveable())
        {
            cellPos.x = nx;
            cellPos.y = ny;
            return;
        }
    }

    // Otherwise collect valid directions so the NPC car never stops
    int validDirs[4];
    int count = 0;
    for (int d = 0; d < 4; d++)
    {
        int nx = cellPos.x + dx[d];
        int ny = cellPos.y + dy[d];
        if (nx >= 0 && nx < Board::COLUMNS && ny >= 0 && ny < Board::ROWS && grid[ny][nx].isDriveable())
        {
            validDirs[count++] = d;
        }
    }

    if (count > 0)
    {
        int chosen = validDirs[GetRandInRange(0, count - 1)];
        currentDir = chosen;
        cellPos.x += dx[chosen];
        cellPos.y += dy[chosen];
    }
}

void Car::refuel(int amount)
{
    fuel += amount / FUEL_RATE;
    if (fuel > MAX_FUEL)
    {
        fuel = MAX_FUEL;
    }
}

void Car::consumeFuel()
{
    if (fuel >= FUEL_CONSUMED_PER_MOVE)
    {
        fuel -= FUEL_CONSUMED_PER_MOVE;
    }
    else
    {
        fuel = 0;
    }
}

bool Car::canMove() const
{
    return fuel >= FUEL_CONSUMED_PER_MOVE;
}

int Car::getFuel() const
{
    return fuel;
}

void Car::draw() const
{
    Position pixelPos = Board::cellToPixel(cellPos);
    // Car cabin + body (rectangle with two circles as specified)
    DrawRoundRect(pixelPos.x + 14, pixelPos.y + 30, 32, 16, color, 5);
    DrawRoundRect(pixelPos.x + 6, pixelPos.y + 15, 48, 20, color, 5);
    // Windshield
    DrawRoundRect(pixelPos.x + 18, pixelPos.y + 32, 24, 10, colors[LIGHT_CYAN], 3);
    // Two wheels
    DrawCircle(pixelPos.x + 17, pixelPos.y + 12, 7, colors[BLACK]);
    DrawCircle(pixelPos.x + 43, pixelPos.y + 12, 7, colors[BLACK]);
}

#include "Board.h"
#include "MyGame.h"
#include "util.h"
#include "helpers.h"
#include <queue>

const Position Board::GARAGE_CELL = Position(0, 0);
const Position Board::PLAYER_START_CELL = Position(0, Board::ROWS - 1);

Board::Board()
{
    reset();
}

void Board::reset()
{
    cars.clear();

    // Generate 35% buildings / 65% roads with guaranteed full reachability
    int totalCells = ROWS * COLUMNS;
    int numberOfBuildings = (totalCells * 35) / 100;

    for (int attempt = 0; attempt < 200; attempt++)
    {
        for (int r = 0; r < ROWS; r++)
        {
            for (int c = 0; c < COLUMNS; c++)
            {
                grid[r][c].setType(Cell::ROAD);
            }
        }
        grid[GARAGE_CELL.y][GARAGE_CELL.x].setType(Cell::GARAGE);

        int placed = 0;
        int guard = 0;
        while (placed < numberOfBuildings && guard < 2000)
        {
            guard++;
            int r = GetRandInRange(0, ROWS - 1);
            int c = GetRandInRange(0, COLUMNS - 1);

            // Keep all 4 corners and player start clear
            if ((r == 0 && c == 0) ||
                (r == ROWS - 1 && c == 0) ||
                (r == 0 && c == COLUMNS - 1) ||
                (r == ROWS - 1 && c == COLUMNS - 1))
            {
                continue;
            }

            if (grid[r][c].isRoad())
            {
                grid[r][c].setType(Cell::BUILDING);
                placed++;
            }
        }

        if (isBoardConnected())
        {
            break;
        }
    }

    // Place 5 obstacles (trees and boxes) without breaking reachability
    int obstaclesPlaced = 0;
    int obstacleGuard = 0;
    while (obstaclesPlaced < 5 && obstacleGuard < 500)
    {
        obstacleGuard++;
        int r = GetRandInRange(1, ROWS - 2);
        int c = GetRandInRange(1, COLUMNS - 2);
        if (!grid[r][c].isRoad()) continue;

        int obsType = (obstaclesPlaced % 2 == 0) ? Cell::TREE : Cell::BOX;
        grid[r][c].setType(obsType);
        if (!isBoardConnected())
        {
            grid[r][c].setType(Cell::ROAD);
        }
        else
        {
            obstaclesPlaced++;
        }
    }

    // Place 3 fuel stations randomly along the side of the road next to buildings
    for (int i = 0; i < NUMBER_OF_FUEL_STATIONS; i++)
    {
        Position pos = getRandomFreeRoadCell(true);
        grid[pos.y][pos.x].setType(Cell::FUELSTATION);
        fuelStationCells[i] = pos;
    }

    // Spawn initial NPC cars
    for (int i = 0; i < INITIAL_CARS; i++)
    {
        addNewCar();
    }

    // Spawn initial passengers and delivery packages
    for (int i = 0; i < NUMBER_OF_PASSENGERS; i++)
    {
        spawnPassenger(i);
    }
    for (int i = 0; i < NUMBER_OF_PACKAGES; i++)
    {
        spawnPackage(i);
    }
}

bool Board::isBoardConnected() const
{
    bool visited[ROWS][COLUMNS] = {};
    int totalDriveable = 0;

    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLUMNS; c++)
        {
            if (grid[r][c].isDriveable())
            {
                totalDriveable++;
            }
        }
    }

    if (!grid[PLAYER_START_CELL.y][PLAYER_START_CELL.x].isDriveable())
    {
        return false;
    }

    std::queue<Position> q;
    q.push(PLAYER_START_CELL);
    visited[PLAYER_START_CELL.y][PLAYER_START_CELL.x] = true;
    int reached = 0;

    const int dx[4] = { 0, 0, -1, 1 };
    const int dy[4] = { 1, -1, 0, 0 };

    while (!q.empty())
    {
        Position cur = q.front();
        q.pop();
        reached++;

        for (int d = 0; d < 4; d++)
        {
            int nx = cur.x + dx[d];
            int ny = cur.y + dy[d];
            if (nx >= 0 && nx < COLUMNS && ny >= 0 && ny < ROWS &&
                !visited[ny][nx] && grid[ny][nx].isDriveable())
            {
                visited[ny][nx] = true;
                q.push(Position(nx, ny));
            }
        }
    }

    // Verify all driveable cells and all 4 corners are reachable
    return reached == totalDriveable &&
           visited[0][0] &&
           visited[0][COLUMNS - 1] &&
           visited[ROWS - 1][0] &&
           visited[ROWS - 1][COLUMNS - 1];
}

bool Board::hasAdjacentBuilding(int r, int c) const
{
    const int dx[4] = { 0, 0, -1, 1 };
    const int dy[4] = { 1, -1, 0, 0 };
    for (int d = 0; d < 4; d++)
    {
        int nx = c + dx[d];
        int ny = r + dy[d];
        if (nx >= 0 && nx < COLUMNS && ny >= 0 && ny < ROWS && grid[ny][nx].isBuilding())
        {
            return true;
        }
    }
    return false;
}

Position Board::getRandomFreeRoadCell(bool preferNearBuilding) const
{
    for (int attempt = 0; attempt < 500; attempt++)
    {
        int r = GetRandInRange(0, ROWS - 1);
        int c = GetRandInRange(0, COLUMNS - 1);
        Position candidate(c, r);

        if (!grid[r][c].isRoad()) continue;
        if (candidate == PLAYER_START_CELL || candidate == GARAGE_CELL) continue;
        if (preferNearBuilding && attempt < 350 && !hasAdjacentBuilding(r, c)) continue;

        bool occupied = false;
        for (size_t i = 0; i < cars.size(); i++)
        {
            if (cars[i].getCellPosition() == candidate) { occupied = true; break; }
        }
        if (occupied) continue;

        for (int i = 0; i < NUMBER_OF_PASSENGERS; i++)
        {
            if (passengers[i].active && !passengers[i].pickedUp && passengers[i].cellPos == candidate)
            {
                occupied = true;
                break;
            }
        }
        if (occupied) continue;

        for (int i = 0; i < NUMBER_OF_PACKAGES; i++)
        {
            if (packages[i].active && !packages[i].pickedUp && packages[i].cellPos == candidate)
            {
                occupied = true;
                break;
            }
        }
        if (!occupied) return candidate;
    }

    return Position(1, ROWS - 1);
}

Position Board::getRandomDestination(const Position& excludePos) const
{
    for (int attempt = 0; attempt < 500; attempt++)
    {
        int r = GetRandInRange(0, ROWS - 1);
        int c = GetRandInRange(0, COLUMNS - 1);
        Position candidate(c, r);
        if (grid[r][c].isRoad() && candidate != excludePos && candidate != GARAGE_CELL)
        {
            return candidate;
        }
    }
    return Position(COLUMNS - 1, 0);
}

void Board::spawnPassenger(int index)
{
    passengers[index].cellPos = getRandomFreeRoadCell(false);
    passengers[index].destination = getRandomDestination(passengers[index].cellPos);
    passengers[index].active = true;
    passengers[index].pickedUp = false;
}

void Board::spawnPackage(int index)
{
    packages[index].cellPos = getRandomFreeRoadCell(true);
    packages[index].destination = getRandomDestination(packages[index].cellPos);
    packages[index].active = true;
    packages[index].pickedUp = false;
}

void Board::addNewCar()
{
    if ((int)cars.size() >= MAX_CARS) return;

    float* npcPalette[] = {
        colors[GREEN],
        colors[SEA_GREEN],
        colors[FOREST_GREEN],
        colors[ORANGE],
        colors[CRIMSON],
        colors[PURPLE],
        colors[DARK_SALMON],
        colors[TEAL]
    };
    int paletteSize = sizeof(npcPalette) / sizeof(npcPalette[0]);

    Car newCar(grid, 9999);
    newCar.setColor(npcPalette[cars.size() % paletteSize]);
    newCar.setCellPosition(getRandomFreeRoadCell(false));
    cars.push_back(newCar);
}

int Board::getActiveCarCount() const
{
    return (int)cars.size();
}

void Board::moveCars()
{
    for (size_t i = 0; i < cars.size(); i++)
    {
        cars[i].moveRandom();
    }
}

bool Board::isNearFuelStation(const Position& cellPos) const
{
    for (int i = 0; i < NUMBER_OF_FUEL_STATIONS; i++)
    {
        if (cellPos.isAdjacent(fuelStationCells[i]))
        {
            return true;
        }
    }
    return false;
}

bool Board::isNearGarage(const Position& cellPos) const
{
    return cellPos.isAdjacent(GARAGE_CELL);
}

bool Board::hasCarAt(const Position& cellPos) const
{
    for (size_t i = 0; i < cars.size(); i++)
    {
        if (cars[i].getCellPosition() == cellPos)
        {
            return true;
        }
    }
    return false;
}

bool Board::hasWaitingPassengerAt(const Position& cellPos) const
{
    for (int i = 0; i < NUMBER_OF_PASSENGERS; i++)
    {
        if (passengers[i].active && !passengers[i].pickedUp && passengers[i].cellPos == cellPos)
        {
            return true;
        }
    }
    return false;
}

bool Board::tryPickup(bool isTaxiMode, const Position& playerPos, Position& outDest)
{
    if (isTaxiMode)
    {
        for (int i = 0; i < NUMBER_OF_PASSENGERS; i++)
        {
            if (passengers[i].active && !passengers[i].pickedUp && playerPos.isAdjacent(passengers[i].cellPos))
            {
                passengers[i].pickedUp = true;
                outDest = passengers[i].destination;
                return true;
            }
        }
    }
    else
    {
        for (int i = 0; i < NUMBER_OF_PACKAGES; i++)
        {
            if (packages[i].active && !packages[i].pickedUp && playerPos.isAdjacent(packages[i].cellPos))
            {
                packages[i].pickedUp = true;
                outDest = packages[i].destination;
                return true;
            }
        }
    }
    return false;
}

bool Board::tryDropoff(bool isTaxiMode, const Position& playerPos)
{
    if (isTaxiMode)
    {
        for (int i = 0; i < NUMBER_OF_PASSENGERS; i++)
        {
            if (passengers[i].active && passengers[i].pickedUp && playerPos.isAdjacent(passengers[i].destination))
            {
                spawnPassenger(i);
                return true;
            }
        }
    }
    else
    {
        for (int i = 0; i < NUMBER_OF_PACKAGES; i++)
        {
            if (packages[i].active && packages[i].pickedUp && playerPos.isAdjacent(packages[i].destination))
            {
                spawnPackage(i);
                return true;
            }
        }
    }
    return false;
}

void Board::display(bool isTaxiMode) const
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLUMNS; j++)
        {
            Position pixelPosition = cellToPixel(Position(j, i));
            int cellType = grid[i][j].getType();
            if (cellType == Cell::BUILDING)
            {
                drawBuilding(pixelPosition);
            }
            else
            {
                drawRoad(pixelPosition);
                if (cellType == Cell::TREE)
                {
                    drawTree(pixelPosition);
                }
                else if (cellType == Cell::BOX)
                {
                    drawBox(pixelPosition);
                }
            }
        }
    }

    drawGarage();
    drawFuelStations();

    // Draw destination highlight first so cars/sprites remain visible on top
    if (isTaxiMode)
    {
        for (int i = 0; i < NUMBER_OF_PASSENGERS; i++)
        {
            if (passengers[i].active && passengers[i].pickedUp)
            {
                passengers[i].drawDestination(cellToPixel(passengers[i].destination));
            }
        }
        for (int i = 0; i < NUMBER_OF_PASSENGERS; i++)
        {
            passengers[i].draw(cellToPixel(passengers[i].cellPos));
        }
    }
    else
    {
        for (int i = 0; i < NUMBER_OF_PACKAGES; i++)
        {
            if (packages[i].active && packages[i].pickedUp)
            {
                packages[i].drawDestination(cellToPixel(packages[i].destination));
            }
        }
        for (int i = 0; i < NUMBER_OF_PACKAGES; i++)
        {
            packages[i].draw(cellToPixel(packages[i].cellPos));
        }
    }

    for (size_t i = 0; i < cars.size(); i++)
    {
        cars[i].draw();
    }
}

Position Board::pixelToCell(Position pixelPosition)
{
    return Position(
        (pixelPosition.x - Game::LEFT_PADDING) / CELL_LENGTH,
        (pixelPosition.y - Game::BOTTOM_PADDING) / CELL_LENGTH
    );
}

Position Board::cellToPixel(Position cellPosition)
{
    return Position(
        (cellPosition.x * CELL_LENGTH) + Game::LEFT_PADDING,
        (cellPosition.y * CELL_LENGTH) + Game::BOTTOM_PADDING
    );
}

void Board::drawBuilding(Position position) const
{
    DrawSquare(position.x, position.y, CELL_LENGTH, colors[BLACK]);
}

void Board::drawRoad(Position position) const
{
    DrawSquare(position.x, position.y, CELL_LENGTH, colors[WHITE]);
    // Subtle lane border
    DrawLine(position.x, position.y, position.x + CELL_LENGTH, position.y, 1, colors[LIGHT_GRAY]);
    DrawLine(position.x, position.y, position.x, position.y + CELL_LENGTH, 1, colors[LIGHT_GRAY]);
}

void Board::drawTree(Position position) const
{
    DrawRectangle(position.x + 25, position.y + 8, 10, 18, colors[SADDLE_BROWN]);
    DrawCircle(position.x + 30, position.y + 36, 15, colors[FOREST_GREEN]);
}

void Board::drawBox(Position position) const
{
    DrawSquare(position.x + 14, position.y + 14, 32, colors[PERU]);
    DrawLine(position.x + 14, position.y + 14, position.x + 46, position.y + 46, 2, colors[SADDLE_BROWN]);
    DrawLine(position.x + 46, position.y + 14, position.x + 14, position.y + 46, 2, colors[SADDLE_BROWN]);
}

void Board::drawGarage() const
{
    Position pos = cellToPixel(GARAGE_CELL);
    DrawSquare(pos.x + 2, pos.y + 2, CELL_LENGTH - 4, colors[GRAY]);
    DrawTriangle(pos.x + 4, pos.y + 36, pos.x + 56, pos.y + 36, pos.x + 30, pos.y + 56, colors[DARK_GRAY]);
    drawBoldString(pos.x + 12, pos.y + 14, "GAR", colors[WHITE]);
}

void Board::drawFuelStations() const
{
    for (int i = 0; i < NUMBER_OF_FUEL_STATIONS; i++)
    {
        Position pos = cellToPixel(fuelStationCells[i]);
        DrawRectangle(pos.x + 12, pos.y + 8, 36, 44, colors[RED]);
        drawBoldString(pos.x + 23, pos.y + 22, "F", colors[WHITE]);
    }
}

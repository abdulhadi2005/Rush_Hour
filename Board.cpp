#include "Board.h"
#include "MyGame.h"
#include "util.h"
#include "helpers.h"


const Position Board::STATION_POSITION = cellToPixel(Position(0, 0));
const Position Board::FUEL_STATION_POSITIONS[NUMBER_OF_FUEL_STATIONS] = {
    cellToPixel(Position(0, ROWS - 1)),
    cellToPixel(Position(COLUMNS - 1, 0)),
    cellToPixel(Position(COLUMNS - 1, ROWS - 1))
};

Board::Board() : cars{ Car(grid, 200), Car(grid, 200), Car(grid, 200) }
{
    cars[0].setColor(colors[GREEN]);
    cars[1].setColor(colors[SEA_GREEN]);
    cars[2].setColor(colors[FOREST_GREEN]);

    int totalCells = ROWS * COLUMNS;
    int numberOfBuildings = totalCells * 0.35;

    int buildingsPlaced = 0;
    while (buildingsPlaced < numberOfBuildings)
    {
        int i = GetRandInRange(1, ROWS - 2);
        int j = GetRandInRange(1, COLUMNS - 2);
        if (grid[i][j].isRoad())
        {
            grid[i][j].setType(Cell::BUILDING);
            buildingsPlaced++;
        }
    }

    // for (int p = 0; p < 3; p++)
    // {
    //     int i, j;
    //     do {
    //         i = GetRandInRange(1, ROWS - 2);
    //         j = GetRandInRange(1, COLUMNS - 2);
    //     } while (!grid[i][j].isRoad());
    //     grid[i][j].setType(Cell::PASSENGER);
    //     passengers[p].position.x = j * CELL_LENGTH + Game::LEFT_PADDING;
    //     passengers[p].position.y = i * CELL_LENGTH + Game::BOTTOM_PADDING;
    // }

}

void Board::moveCars()
{
    for (int i = 0; i < NUMBER_OF_CARS; i++)
    {
        cars[i].moveRandom();
    }
}

void Board::display()
{
    Position pixelPosition;

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLUMNS; j++)
        {
            pixelPosition = cellToPixel(Position(j, i));
            if (grid[i][j].isRoad())
            {
                drawRoad(pixelPosition);
            }
            else
            {
                drawBuilding(pixelPosition);
            }
        }
    }

    drawStation();
    drawFuelStations();
    for (int i = 0; i < NUMBER_OF_CARS; i++)
    {
        cars[i].draw();
    }
    // for (int i = 0; i < NUMBER_OF_PASSENGERS; i++)
    // {
    //     passengers[i].draw();
    // }
    // for (int i = 0; i < NUMBER_OF_PACKAGESS; i++)
    // {
    //     packages[i].draw();
    // }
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


void Board::drawBuilding(Position position)
{
    DrawSquare(position.x, position.y, CELL_LENGTH, colors[BLACK]);
}

void Board::drawRoad(Position position)
{
    DrawSquare(position.x, position.y, CELL_LENGTH, colors[WHITE]);
}

void Board::drawStation()
{
    DrawSquare(STATION_POSITION.x, STATION_POSITION.y, 30, colors[ORANGE]);
}

void Board::drawFuelStations()
{
    for (int i = 0; i < NUMBER_OF_FUEL_STATIONS; i++)
    {
        DrawSquare(FUEL_STATION_POSITIONS[i].x + 15, FUEL_STATION_POSITIONS[i].y + 15, 30, colors[RED]);
        drawBoldString(FUEL_STATION_POSITIONS[i].x + 22, FUEL_STATION_POSITIONS[i].y + 20, "F", colors[BLACK]);
    }
}
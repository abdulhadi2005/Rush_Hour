#ifndef BOARD_H
#define BOARD_H

#include "Passenger.h"
#include "Package.h"
#include "Position.h"
#include "Car.h"
#include "Cell.h"
#include "util.h"

class Board
{
public:
    static constexpr int ROWS = 11;
    static constexpr int COLUMNS = 20;
    static const int CELL_LENGTH = 60;
    static const int NUMBER_OF_CARS = 3;
    static const int NUMBER_OF_PASSENGERS = 3;
    static const int NUMBER_OF_PACKAGESS = 3;
    static const int NUMBER_OF_FUEL_STATIONS = 3;

    static const Position STATION_POSITION;
    static const Position FUEL_STATION_POSITIONS[NUMBER_OF_FUEL_STATIONS];
    Cell grid[ROWS][COLUMNS];

private:
    Car cars[NUMBER_OF_CARS];
    Passenger passengers[NUMBER_OF_PASSENGERS];
    Package packages[NUMBER_OF_PACKAGESS];

public:
    Board();
    void moveCars();
    void display();

    static Position pixelToCell(Position pixelPosition);
    static Position cellToPixel(Position cellPosition);
    void drawBuilding(Position position);
    void drawRoad(Position position);
    void drawStation();
    void drawFuelStations();
};

#endif /* BOARD_H */
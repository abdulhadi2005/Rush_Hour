#ifndef BOARD_H
#define BOARD_H

#include "Passenger.h"
#include "Package.h"
#include "Position.h"
#include "Car.h"
#include "Cell.h"
#include "util.h"
#include <vector>

class Board
{
public:
    static const int ROWS = 11;
    static const int COLUMNS = 20;
    static const int CELL_LENGTH = 60;
    static const int INITIAL_CARS = 3;
    static const int MAX_CARS = 10;
    static const int NUMBER_OF_PASSENGERS = 3;
    static const int NUMBER_OF_PACKAGES = 3;
    static const int NUMBER_OF_FUEL_STATIONS = 3;

    static const Position GARAGE_CELL;
    static const Position PLAYER_START_CELL;
    Cell grid[ROWS][COLUMNS];

private:
    std::vector<Car> cars;
    Passenger passengers[NUMBER_OF_PASSENGERS];
    Package packages[NUMBER_OF_PACKAGES];
    Position fuelStationCells[NUMBER_OF_FUEL_STATIONS];

    bool isBoardConnected() const;
    bool hasAdjacentBuilding(int r, int c) const;
    Position getRandomFreeRoadCell(bool preferNearBuilding = false) const;
    Position getRandomDestination(const Position& excludePos) const;
    void spawnPassenger(int index);
    void spawnPackage(int index);

public:
    Board();
    void reset();
    void moveCars();
    void addNewCar();
    int getActiveCarCount() const;

    void display(bool isTaxiMode) const;

    bool isNearFuelStation(const Position& cellPos) const;
    bool isNearGarage(const Position& cellPos) const;
    bool hasCarAt(const Position& cellPos) const;
    bool hasWaitingPassengerAt(const Position& cellPos) const;

    bool tryPickup(bool isTaxiMode, const Position& playerPos, Position& outDest);
    bool tryDropoff(bool isTaxiMode, const Position& playerPos);

    static Position pixelToCell(Position pixelPosition);
    static Position cellToPixel(Position cellPosition);

    void drawBuilding(Position position) const;
    void drawRoad(Position position) const;
    void drawTree(Position position) const;
    void drawBox(Position position) const;
    void drawGarage() const;
    void drawFuelStations() const;
};

#endif /* BOARD_H */

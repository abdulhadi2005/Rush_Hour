#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Car.h"
#include "Driver.h"
#include "TaxiDriver.h"
#include "DeliveryDriver.h"
#include "Cell.h"
#include "Board.h"

class Player
{
public:
    static const int REFUEL_COST = 10;
    static const int REFUEL_AMOUNT = 40;

    Car car;
    std::string name;

private:
    int wallet;
    int score;
    int jobsCompleted;
    bool carrying;
    Driver* role;

public:
    Player(Cell (*grid)[Board::COLUMNS]);
    ~Player();

    void reset();
    void setRole(bool isTaxi);
    void changeRole();
    bool isTaxiMode() const;
    Driver* getRole() const;

    void addScore(int points);
    void addFare(int amount);
    bool refuel();

    int getScore() const;
    int getWallet() const;
    int getJobsCompleted() const;
    void incrementJobsCompleted();

    bool isCarrying() const;
    void setCarrying(bool value);
};

#endif /* PLAYER_H */

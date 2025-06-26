#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Car.h"
#include "Driver.h"
#include "TaxiDriver.h"
#include "DeliveryDriver.h"
#include "Cell.h"
#include "Board.h"

using namespace std;

class Player
{
public:
    Car car;
    string name;
    
private:
    int wallet;
    int score;
    int currentRole;
    Driver* role;

public:
    Player(Cell (*grid)[Board::COLUMNS]);
    void changeRole();
    void addScore(int points);
    void refuel();
    int getScore();
    double getWallet();
    ~Player();
};

#endif /* PLAYER_H */
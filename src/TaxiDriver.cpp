#include "TaxiDriver.h"
#include "util.h"

std::string TaxiDriver::getRoleName() const
{
    return "Taxi Driver";
}

bool TaxiDriver::isTaxi() const
{
    return true;
}

int TaxiDriver::getDropScore() const
{
    return 10;
}

int TaxiDriver::getFare() const
{
    return 15;
}

int TaxiDriver::getPersonPenalty() const
{
    return -5;
}

int TaxiDriver::getObstaclePenalty() const
{
    return -2;
}

int TaxiDriver::getCarPenalty() const
{
    return -3;
}

float* TaxiDriver::getCarColor() const
{
    return colors[YELLOW];
}

std::string TaxiDriver::performTask(bool pickingUp) const
{
    if (pickingUp)
    {
        return "Passenger picked up! Drive to GREEN drop-off.";
    }
    return "Passenger dropped off! +10 pts, +$15 fare.";
}

#include "DeliveryDriver.h"
#include "util.h"

std::string DeliveryDriver::getRoleName() const
{
    return "Delivery Driver";
}

bool DeliveryDriver::isTaxi() const
{
    return false;
}

int DeliveryDriver::getDropScore() const
{
    return 20;
}

int DeliveryDriver::getFare() const
{
    return 25;
}

int DeliveryDriver::getPersonPenalty() const
{
    return -8;
}

int DeliveryDriver::getObstaclePenalty() const
{
    return -4;
}

int DeliveryDriver::getCarPenalty() const
{
    return -5;
}

float* DeliveryDriver::getCarColor() const
{
    return colors[DODGER_BLUE];
}

std::string DeliveryDriver::performTask(bool pickingUp) const
{
    if (pickingUp)
    {
        return "Package picked up! Deliver to GREEN drop-off.";
    }
    return "Package delivered! +20 pts, +$25 fare.";
}

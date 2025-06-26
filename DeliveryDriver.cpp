#include "DeliveryDriver.h"
#include <iostream>

using namespace std;

void DeliveryDriver::performTask()
{
    cout << "Picked up a package\n";
}

double DeliveryDriver::getFare()
{
    return 15.0;
}
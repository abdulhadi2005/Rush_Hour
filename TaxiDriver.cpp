#include "TaxiDriver.h"
#include <iostream>

using namespace std;

void TaxiDriver::performTask()
{
    cout << "Picked up a passenger\n";
}

double TaxiDriver::getFare()
{
    return 10.0;
}
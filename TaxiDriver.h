#ifndef TAXIDRIVER_H
#define TAXIDRIVER_H

#include "Driver.h"

class TaxiDriver : public Driver
{
private:
    //Passenger currentPassenger;

public:
    void performTask();
    double getFare();
};

#endif /* TAXIDRIVER_H */
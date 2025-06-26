#ifndef DELIVERYDRIVER_H
#define DELIVERYDRIVER_H

#include "Driver.h"

class DeliveryDriver : public Driver
{
private:
    //Package currentPackage;

public:
    void performTask();
    double getFare();
};

#endif /* DELIVERYDRIVER_H */
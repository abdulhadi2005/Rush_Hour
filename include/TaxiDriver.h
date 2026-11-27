#ifndef TAXIDRIVER_H
#define TAXIDRIVER_H

#include "Driver.h"

class TaxiDriver : public Driver
{
public:
    std::string getRoleName() const override;
    bool isTaxi() const override;
    int getDropScore() const override;
    int getFare() const override;
    int getPersonPenalty() const override;
    int getObstaclePenalty() const override;
    int getCarPenalty() const override;
    float* getCarColor() const override;
    std::string performTask(bool pickingUp) const override;
};

#endif /* TAXIDRIVER_H */

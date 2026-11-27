#ifndef DELIVERYDRIVER_H
#define DELIVERYDRIVER_H

#include "Driver.h"

class DeliveryDriver : public Driver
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

#endif /* DELIVERYDRIVER_H */

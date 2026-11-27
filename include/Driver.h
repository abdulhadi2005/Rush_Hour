#ifndef DRIVER_H
#define DRIVER_H

#include <string>

class Driver
{
public:
    virtual std::string getRoleName() const = 0;
    virtual bool isTaxi() const = 0;
    virtual int getDropScore() const = 0;
    virtual int getFare() const = 0;
    virtual int getPersonPenalty() const = 0;
    virtual int getObstaclePenalty() const = 0;
    virtual int getCarPenalty() const = 0;
    virtual float* getCarColor() const = 0;
    virtual std::string performTask(bool pickingUp) const = 0;
    virtual ~Driver() {}
};

#endif /* DRIVER_H */

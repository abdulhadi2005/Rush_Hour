#ifndef DRIVER_H
#define DRIVER_H

class Driver
{
public:
    void performTask();
    double getFare();
    virtual ~Driver() {}
};

#endif /* DRIVER_H */
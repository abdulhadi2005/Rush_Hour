#ifndef TIMER_H
#define TIMER_H

#include <ctime>

class Timer
{
private:
    int maxTime;
    time_t startTime;
    time_t currentTime;

public:
    Timer(int maxTime);
    int getMaxTime() const;
    void start();
    void update();
    bool isTimeUp() const;
    int getTimeLeft() const;
    int getTimeSpent() const;
};

#endif /* TIMER_H */

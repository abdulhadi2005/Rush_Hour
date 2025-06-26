#include "Timer.h"


Timer::Timer(int maxTime)
{
    this->maxTime = maxTime;
}

int Timer::getMaxTime()
{
    return maxTime;
}

void Timer::start()
{
    time(&startTime);
}

void Timer::update()
{
    time(&currentTime);
}

bool Timer::isTimeUp()
{
    return getTimeLeft() <= 0;
}

int Timer::getTimeLeft()
{
    return maxTime - difftime(currentTime, startTime);;
}
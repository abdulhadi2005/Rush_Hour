#include "Timer.h"

Timer::Timer(int maxTime) : maxTime(maxTime), startTime(0), currentTime(0)
{
}

int Timer::getMaxTime() const
{
    return maxTime;
}

void Timer::start()
{
    time(&startTime);
    currentTime = startTime;
}

void Timer::update()
{
    time(&currentTime);
}

bool Timer::isTimeUp() const
{
    return getTimeLeft() <= 0;
}

int Timer::getTimeLeft() const
{
    int left = maxTime - (int)difftime(currentTime, startTime);
    return left < 0 ? 0 : left;
}

int Timer::getTimeSpent() const
{
    int spent = (int)difftime(currentTime, startTime);
    return spent < 0 ? 0 : spent;
}

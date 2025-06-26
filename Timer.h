#include <ctime>

class Timer
{
public:

private:
    int maxTime;
    time_t startTime;
    time_t currentTime;

public:
    Timer(int maxTime);
    int getMaxTime();
    void start();
    void update();
    bool isTimeUp();
    int getTimeLeft();
};
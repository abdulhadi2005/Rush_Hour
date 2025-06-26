#ifndef PASSENGER_H
#define PASSENGER_H

#include "Position.h"
#include "util.h"
#include "helpers.h"

class Passenger 
{
public:
    Position position;
    Position destination;
    void draw()
    {        
        DrawCircle(position.x + 15, position.y + 15, 15, colors[YELLOW]);
        DrawLine(position.x + 15, position.y + 15, position.x + 15, position.y, 5, colors[BLACK]);
    }
};

#endif /* PASSENGER_H */
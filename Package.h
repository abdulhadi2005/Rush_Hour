#ifndef PACKAGE_H
#define PACKAGE_H

#include "Position.h"
#include "util.h"
#include "helpers.h"


class Package 
{
public:
    Position position;
    Position destination;
    void draw()
    {
        DrawSquare(position.x + 15, position.y + 15, 30, colors[BURLY_WOOD]);
        drawBoldString(position.x + 22, position.y + 20, "P", colors[BLACK]);
    }
};

#endif /* PACKAGE_H */
#ifndef PACKAGE_H
#define PACKAGE_H

#include "Position.h"
#include "util.h"
#include "helpers.h"

class Package
{
public:
    Position cellPos;
    Position destination;
    bool active;
    bool pickedUp;

    Package() : active(false), pickedUp(false) {}

    void draw(const Position& pixelPos) const
    {
        if (!active || pickedUp) return;

        // Brown square box representing delivery package
        DrawSquare(pixelPos.x + 12, pixelPos.y + 12, 36, colors[SADDLE_BROWN]);
        DrawLine(pixelPos.x + 12, pixelPos.y + 30, pixelPos.x + 48, pixelPos.y + 30, 2, colors[BURLY_WOOD]);
        drawBoldString(pixelPos.x + 23, pixelPos.y + 22, "P", colors[WHITE]);
    }

    void drawDestination(const Position& destPixelPos) const
    {
        if (!active || !pickedUp) return;
        DrawSquare(destPixelPos.x + 4, destPixelPos.y + 4, 52, colors[LIME_GREEN]);
        drawBoldString(destPixelPos.x + 8, destPixelPos.y + 24, "DROP", colors[BLACK]);
    }
};

#endif /* PACKAGE_H */

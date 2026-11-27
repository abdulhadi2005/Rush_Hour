#ifndef PASSENGER_H
#define PASSENGER_H

#include "Position.h"
#include "util.h"
#include "helpers.h"

class Passenger
{
public:
    Position cellPos;
    Position destination;
    bool active;
    bool pickedUp;

    Passenger() : active(false), pickedUp(false) {}

    void draw(const Position& pixelPos) const
    {
        if (!active || pickedUp) return;

        int cx = pixelPos.x + 30;
        int cy = pixelPos.y + 42;
        // Stick figure: head, torso, arms, legs
        DrawCircle(cx, cy, 7, colors[PEACH_PUFF]);
        DrawLine(cx, cy - 7, cx, pixelPos.y + 18, 3, colors[BLACK]);
        DrawLine(cx - 10, cy - 15, cx + 10, cy - 15, 3, colors[BLACK]);
        DrawLine(cx, pixelPos.y + 18, cx - 8, pixelPos.y + 6, 3, colors[BLACK]);
        DrawLine(cx, pixelPos.y + 18, cx + 8, pixelPos.y + 6, 3, colors[BLACK]);
    }

    void drawDestination(const Position& destPixelPos) const
    {
        if (!active || !pickedUp) return;
        DrawSquare(destPixelPos.x + 4, destPixelPos.y + 4, 52, colors[LIME_GREEN]);
        drawBoldString(destPixelPos.x + 8, destPixelPos.y + 24, "DROP", colors[BLACK]);
    }
};

#endif /* PASSENGER_H */

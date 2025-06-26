#include "util.h"

int getCenterCoordinate(int referenceCoordinate, int containerLength, int elementLength)
{
    return referenceCoordinate + (containerLength - elementLength) / 2;
}

void drawStringWithBackgroundColor(float x, float y, float backgroundWidth, float backgroundHeight, float* backgroundColor, 
    float radius, const string& text, float* textColor)
{
    DrawRoundRect(x, y, backgroundWidth, backgroundHeight, backgroundColor, radius);
    // Assuming string height
    DrawString(x + 20, getCenterCoordinate(y, backgroundHeight, 13), text, textColor);
}

void drawBoldString(float x, float y, const string& str, float* color)
{
    DrawString(x - 1, y, str, color);
    DrawString(x, y - 1, str, color);
    DrawString(x, y, str, color);
    DrawString(x + 1, y, str, color);
    DrawString(x, y + 1, str, color);
}

bool isInRectangle(int x, int y, int rectangleX, int rectangleY, int rectangleWidth, int rectangleHeight)
{
    return x >= rectangleX && x <= rectangleX + rectangleWidth
		&& y >= rectangleY && y <= rectangleY + rectangleHeight;
}
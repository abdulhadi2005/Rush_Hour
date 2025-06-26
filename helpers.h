#ifndef HELPERS_H
#define HELPERS_H

#include <string>
using namespace std;

int getCenterCoordinate(int referenceCoordinate, int containerLength, int elementLength);

void drawStringWithBackgroundColor(float x, float y, float backgroundWidth, float backgroundHeight, float* backgroundColor, 
    float radius, const string& text, float* textColor);

void drawBoldString(float x, float y, const string& str, float* color);

bool isInRectangle(int x, int y, int rectangleX, int rectangleY, int rectangleWidth, int rectangleHeight);

#endif /* HELPERS_H */

#ifndef CELL_H
#define CELL_H

class Cell
{
public:
    static const int CAR = 0;
    static const int ROAD = 1;
    static const int FUELSTATION = 2;
    static const int PASSENGER = 3;
    static const int PACKAGE = 4;
    static const int BUILDING = 5;

private:
    int type;

public:
    Cell()
    {
        type = ROAD;
    }

    void setType(int type)
    {
        this->type = type;
    }

    bool isRoad()
    {
        return type == ROAD;
    }

    bool isBuilding()
    {
        return type == BUILDING;
    }
};

#endif /* CELL_H */
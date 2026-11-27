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
    static const int TREE = 6;
    static const int BOX = 7;
    static const int GARAGE = 8;

private:
    int type;

public:
    Cell() : type(ROAD) {}

    void setType(int type)
    {
        this->type = type;
    }

    int getType() const
    {
        return type;
    }

    bool isRoad() const
    {
        return type == ROAD;
    }

    bool isBuilding() const
    {
        return type == BUILDING;
    }

    bool isObstacle() const
    {
        return type == TREE || type == BOX;
    }

    bool isFuelStation() const
    {
        return type == FUELSTATION;
    }

    bool isGarage() const
    {
        return type == GARAGE;
    }

    bool isDriveable() const
    {
        return type == ROAD || type == FUELSTATION || type == GARAGE;
    }
};

#endif /* CELL_H */

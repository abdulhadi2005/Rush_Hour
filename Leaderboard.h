#ifndef LEAERBOARD_H
#define LEAERBOARD_H

#include <string>
#include <fstream>
#include "Position.h"
using namespace std;

class Leaderboard
{
public:
    static constexpr unsigned int MAX_NUMBER_OF_RECORDS = 10;
    static constexpr int MAX_PLAYER_NAME_LENGTH = 13;
    static constexpr int PLAYER_NAME_ARRAY_LENGTH = MAX_PLAYER_NAME_LENGTH + 1; // +1 is for null char
    static const int RECORD_LENGTH = sizeof(int) + PLAYER_NAME_ARRAY_LENGTH;

    static const Position LEADERBOARD_POSITION;
    static const int LEADERBOARD_WIDTH = 500;
    static const int LEADERBOARD_HEIGHT = 600;

    static const int RECORD_HEIGHT = 35;

    static const Position BACK_BUTTON_POSITION;
    static const int BACK_BUTTON_HEIGHT = 40;
    static const int BACK_BUTTON_WIDTH = 100;



private:
    int scores[MAX_NUMBER_OF_RECORDS];
    string playerNames[MAX_NUMBER_OF_RECORDS];

    string fileName;
    fstream file;
    int numberOfRecords;

public:
    Leaderboard(string fileName);
    void loadScores();
    void addScore(string name, int score);
    void display();

    bool fileExists();
    void createFile();
    bool isBackButton(int x, int y);
};


#endif /* LEADERBOARD_H */
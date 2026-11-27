#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <string>
#include <fstream>
#include "Position.h"

class Leaderboard
{
public:
    static const int MAX_NUMBER_OF_RECORDS = 10;
    static const int MAX_PLAYER_NAME_LENGTH = 13;
    static const int PLAYER_NAME_ARRAY_LENGTH = MAX_PLAYER_NAME_LENGTH + 1;
    static const int RECORD_LENGTH = sizeof(int) + PLAYER_NAME_ARRAY_LENGTH;

    static const Position LEADERBOARD_POSITION;
    static const int LEADERBOARD_WIDTH = 520;
    static const int LEADERBOARD_HEIGHT = 600;
    static const int RECORD_HEIGHT = 36;

    static const Position BACK_BUTTON_POSITION;
    static const int BACK_BUTTON_HEIGHT = 44;
    static const int BACK_BUTTON_WIDTH = 140;

private:
    int scores[MAX_NUMBER_OF_RECORDS];
    std::string playerNames[MAX_NUMBER_OF_RECORDS];

    std::string fileName;
    int numberOfRecords;

    void saveScores();

public:
    Leaderboard(const std::string& fileName);
    void loadScores();
    void addScore(const std::string& name, int score);
    void display() const;

    bool fileExists() const;
    void createFile() const;
    bool isBackButton(int x, int y) const;
};

#endif /* LEADERBOARD_H */

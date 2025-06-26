#include "Leaderboard.h"
#include "helpers.h"
#include "MyGame.h"
#include "util.h"


const Position Leaderboard::LEADERBOARD_POSITION = Position(
	getCenterCoordinate(0, Game::WINDOW_WIDTH, LEADERBOARD_WIDTH),
	getCenterCoordinate(0, Game::WINDOW_HEIGHT, LEADERBOARD_HEIGHT)
);

const Position Leaderboard::BACK_BUTTON_POSITION = Position(
	getCenterCoordinate(LEADERBOARD_POSITION.x, LEADERBOARD_WIDTH, BACK_BUTTON_WIDTH),
	LEADERBOARD_POSITION.y + 20
);

Leaderboard::Leaderboard(string fileName)
{
    this->fileName = fileName;
    numberOfRecords = 0;

    if (!fileExists())
    {
        createFile();
    }

    int fileSize;
    file.open(fileName, ios::in);
    if (file.is_open())
    {
        file.seekg(0, std::ios::end);
        fileSize = file.tellg();
        numberOfRecords = fileSize / RECORD_LENGTH;
        file.close();
    }
}

bool Leaderboard::fileExists()
{
    file.open(fileName, ios::in);
    bool exists = file.is_open();
    file.close();
    return exists;
}

void Leaderboard::createFile()
{
    file.open(fileName, ios::out);
    file.close();
}


void Leaderboard::loadScores()
{
    file.open(fileName, ios::in | ios::binary);

    if (file.is_open())
    {
        char playerName[PLAYER_NAME_ARRAY_LENGTH];
        for (int i = 0; i < numberOfRecords; i++)
        {
            file.read(playerName, PLAYER_NAME_ARRAY_LENGTH);
            file.read((char*)&scores[i], sizeof(scores[0]));

            playerNames[i].clear();
            for (int j = 0; j < MAX_PLAYER_NAME_LENGTH; j++)
            {
                if (playerName[j] == '\0')
                {
                    break;
                }
                else
                {
                    playerNames[i].push_back(playerName[j]);
                }
            }
        }

        file.close();
    }
}

void Leaderboard::addScore(string name, int score)
{
    file.open(fileName, ios::out | ios::binary);

    if (file.is_open())
    {
        int startIndex = numberOfRecords;
        if (numberOfRecords == MAX_NUMBER_OF_RECORDS)
        {
            startIndex--;
        }
        else if (numberOfRecords < MAX_NUMBER_OF_RECORDS)
        {
            numberOfRecords++;
        }

        // right shifting
        for (int i = startIndex; i > 0; i--)
        {
            playerNames[i] = playerNames[i - 1];
            scores[i] = scores[i - 1];
        }
        playerNames[0] = name.substr(0, MAX_PLAYER_NAME_LENGTH);
        scores[0] = score;

        char playerName[PLAYER_NAME_ARRAY_LENGTH];
        for (int i = 0; i < numberOfRecords; i++)
        {
            int j;
            for (j = 0; j < playerNames[i].length() && j < MAX_PLAYER_NAME_LENGTH; j++)
            {
                playerName[j] = playerNames[i][j];
            }
            playerName[j] = '\0';
            file.write(playerName, PLAYER_NAME_ARRAY_LENGTH);
            file.write((char*)&scores[i], sizeof(scores[0]));
        }

        file.close();
    }
}

void Leaderboard::display()
{
    DrawRoundRect(LEADERBOARD_POSITION.x, LEADERBOARD_POSITION.y, LEADERBOARD_WIDTH, LEADERBOARD_HEIGHT, colors[DARK_GRAY], 0);
    drawBoldString(LEADERBOARD_POSITION.x + 150 , LEADERBOARD_POSITION.y + LEADERBOARD_HEIGHT - 50, "LEADERBOARD", colors[BLACK]);

    int y = LEADERBOARD_POSITION.y + LEADERBOARD_HEIGHT - 100;
    const int leftMargin = 30;
    const int col1X = LEADERBOARD_POSITION.x + leftMargin;
    const int col2X = LEADERBOARD_POSITION.x + LEADERBOARD_WIDTH / 2 + leftMargin;

    DrawLine(col2X - leftMargin, y + 20, col2X - leftMargin, LEADERBOARD_POSITION.y + 100, 3, colors[BLACK]);

    drawBoldString(col1X, y, "NAMES", colors[BLACK]);
    drawBoldString(col2X, y, "SCORES", colors[BLACK]);

    for (int i = 0; i < numberOfRecords; i++)
    {
        y -= RECORD_HEIGHT;
        DrawString(col1X, y, playerNames[i], colors[YELLOW_GREEN]);
        DrawString(col2X, y, Num2Str(scores[i]), colors[YELLOW_GREEN]);
    }

    drawStringWithBackgroundColor(BACK_BUTTON_POSITION.x, BACK_BUTTON_POSITION.y, BACK_BUTTON_WIDTH, BACK_BUTTON_HEIGHT, colors[BLACK], 0, 
		"Back", colors[WHITE]);
}

bool Leaderboard::isBackButton(int x, int y)
{
    return isInRectangle(x, y, BACK_BUTTON_POSITION.x, BACK_BUTTON_POSITION.y, BACK_BUTTON_WIDTH, BACK_BUTTON_HEIGHT);
}
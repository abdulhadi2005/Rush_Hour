#include "Leaderboard.h"
#include "helpers.h"
#include "MyGame.h"
#include "util.h"
#include <cstring>

const Position Leaderboard::LEADERBOARD_POSITION = Position(
    getCenterCoordinate(0, Game::WINDOW_WIDTH, LEADERBOARD_WIDTH),
    getCenterCoordinate(0, Game::WINDOW_HEIGHT, LEADERBOARD_HEIGHT)
);

const Position Leaderboard::BACK_BUTTON_POSITION = Position(
    getCenterCoordinate(LEADERBOARD_POSITION.x, LEADERBOARD_WIDTH, BACK_BUTTON_WIDTH),
    LEADERBOARD_POSITION.y + 24
);

Leaderboard::Leaderboard(const std::string& fileName)
    : fileName(fileName), numberOfRecords(0)
{
    for (int i = 0; i < MAX_NUMBER_OF_RECORDS; i++)
    {
        scores[i] = 0;
    }

    if (!fileExists())
    {
        createFile();
    }
}

bool Leaderboard::fileExists() const
{
    std::ifstream in(fileName.c_str(), std::ios::in | std::ios::binary);
    return in.is_open();
}

void Leaderboard::createFile() const
{
    std::ofstream out(fileName.c_str(), std::ios::out | std::ios::binary);
    out.close();
}

void Leaderboard::loadScores()
{
    std::ifstream in(fileName.c_str(), std::ios::in | std::ios::binary);
    if (!in.is_open()) return;

    in.seekg(0, std::ios::end);
    int fileSize = (int)in.tellg();
    in.seekg(0, std::ios::beg);

    numberOfRecords = fileSize / RECORD_LENGTH;
    if (numberOfRecords > MAX_NUMBER_OF_RECORDS)
    {
        numberOfRecords = MAX_NUMBER_OF_RECORDS;
    }

    char playerName[PLAYER_NAME_ARRAY_LENGTH];
    for (int i = 0; i < numberOfRecords; i++)
    {
        in.read(playerName, PLAYER_NAME_ARRAY_LENGTH);
        playerName[MAX_PLAYER_NAME_LENGTH] = '\0';
        in.read(reinterpret_cast<char*>(&scores[i]), sizeof(scores[i]));
        playerNames[i] = std::string(playerName);
    }
    in.close();
}

void Leaderboard::saveScores()
{
    std::ofstream out(fileName.c_str(), std::ios::out | std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return;

    char playerName[PLAYER_NAME_ARRAY_LENGTH];
    for (int i = 0; i < numberOfRecords; i++)
    {
        std::memset(playerName, 0, PLAYER_NAME_ARRAY_LENGTH);
        std::strncpy(playerName, playerNames[i].c_str(), MAX_PLAYER_NAME_LENGTH);
        out.write(playerName, PLAYER_NAME_ARRAY_LENGTH);
        out.write(reinterpret_cast<const char*>(&scores[i]), sizeof(scores[i]));
    }
    out.close();
}

void Leaderboard::addScore(const std::string& name, int score)
{
    std::string cleanName = name.empty() ? "Player" : name.substr(0, MAX_PLAYER_NAME_LENGTH);

    // If leaderboard is full and new score doesn't beat the lowest, do not add
    if (numberOfRecords == MAX_NUMBER_OF_RECORDS && score <= scores[numberOfRecords - 1])
    {
        return;
    }

    if (numberOfRecords < MAX_NUMBER_OF_RECORDS)
    {
        numberOfRecords++;
    }

    // Insert in descending order
    int insertIdx = numberOfRecords - 1;
    while (insertIdx > 0 && score > scores[insertIdx - 1])
    {
        scores[insertIdx] = scores[insertIdx - 1];
        playerNames[insertIdx] = playerNames[insertIdx - 1];
        insertIdx--;
    }

    scores[insertIdx] = score;
    playerNames[insertIdx] = cleanName;

    saveScores();
}

void Leaderboard::display() const
{
    DrawRoundRect(LEADERBOARD_POSITION.x, LEADERBOARD_POSITION.y, LEADERBOARD_WIDTH, LEADERBOARD_HEIGHT, colors[DARK_SLATE_GRAY], 12);
    drawBoldString(LEADERBOARD_POSITION.x + 175, LEADERBOARD_POSITION.y + LEADERBOARD_HEIGHT - 50, "LEADERBOARD", colors[GOLD]);

    int y = LEADERBOARD_POSITION.y + LEADERBOARD_HEIGHT - 95;
    const int colRankX = LEADERBOARD_POSITION.x + 35;
    const int colNameX = LEADERBOARD_POSITION.x + 105;
    const int colScoreX = LEADERBOARD_POSITION.x + 370;

    drawBoldString(colRankX, y, "RANK", colors[WHITE]);
    drawBoldString(colNameX, y, "PLAYER", colors[WHITE]);
    drawBoldString(colScoreX, y, "SCORE", colors[WHITE]);
    DrawLine(LEADERBOARD_POSITION.x + 25, y - 10, LEADERBOARD_POSITION.x + LEADERBOARD_WIDTH - 25, y - 10, 2, colors[SILVER]);

    if (numberOfRecords == 0)
    {
        DrawString(LEADERBOARD_POSITION.x + 160, LEADERBOARD_POSITION.y + LEADERBOARD_HEIGHT / 2, "No high scores yet!", colors[SILVER]);
    }
    else
    {
        for (int i = 0; i < numberOfRecords; i++)
        {
            y -= RECORD_HEIGHT;
            DrawString(colRankX + 8, y, Num2Str(i + 1) + ".", colors[YELLOW_GREEN]);
            DrawString(colNameX, y, playerNames[i], colors[WHITE]);
            DrawString(colScoreX + 10, y, Num2Str(scores[i]), colors[GOLD]);
        }
    }

    drawStringWithBackgroundColor(
        BACK_BUTTON_POSITION.x, BACK_BUTTON_POSITION.y,
        BACK_BUTTON_WIDTH, BACK_BUTTON_HEIGHT,
        colors[BLACK], 8, "   Back", colors[WHITE]
    );
}

bool Leaderboard::isBackButton(int x, int y) const
{
    return isInRectangle(x, y, BACK_BUTTON_POSITION.x, BACK_BUTTON_POSITION.y, BACK_BUTTON_WIDTH, BACK_BUTTON_HEIGHT);
}

#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Player.h"
#include "Leaderboard.h"
#include "Timer.h"
#include "Position.h"
#include <string>

class Game
{
public:
    static const int TOP_PADDING = 70;
    static const int BOTTOM_PADDING = 65;
    static const int LEFT_PADDING = 30;
    static const int RIGHT_PADDING = 30;

    static const int WINDOW_HEIGHT = Board::ROWS * Board::CELL_LENGTH + TOP_PADDING + BOTTOM_PADDING;
    static const int WINDOW_WIDTH = Board::COLUMNS * Board::CELL_LENGTH + LEFT_PADDING + RIGHT_PADDING;

    static const int MENU_HEIGHT = 420;
    static const int MENU_WIDTH = 560;
    static const Position MENU_POSITION;

    static const int BUTTON_HEIGHT = 48;
    static const int BUTTON_WIDTH = 240;
    static const int BUTTON_MARGIN = 18;

    enum State {
        MENU_MAIN,
        MENU_ROLE,
        MENU_NAME,
        LEADERBOARD,
        PLAYING,
        MENU_SWITCH_ROLE,
        GAME_OVER
    };

private:
    Timer timer;
    Board board;
    Player player;
    Leaderboard leaderboard;

    State state;
    bool playerWon;
    std::string endReason;
    std::string enteredPlayerName;
    std::string statusMessage;

    int frameCounter;
    int carMoveIntervalFrames;

    void startNewMatch();
    void endGame(bool won, const std::string& reason);

    Position getButtonPosition(int buttonNumber, int numberOfButtons) const;
    bool isMenuButton(int x, int y, int buttonNumber, int numberOfButtons) const;

    void drawMainMenu() const;
    void drawRoleMenu() const;
    void drawNameMenu() const;
    void drawSwitchRoleMenu() const;
    void drawGameOver() const;
    void drawHUD() const;

public:
    Game();
    void start();
    void update();
    void display();
    void handleNonPrintableKey(int key, int x, int y);
    void handleMouseClick(int button, int state, int x, int y);
    void handlePrintableKey(unsigned char key, int x, int y);
};

#endif /* GAME_H */

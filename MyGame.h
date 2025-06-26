#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Player.h"
#include "Leaderboard.h"
#include "Timer.h"
#include "Position.h"

class Game
{
public:
    static const int TOP_PADDING = 60;
    static const int BOTTOM_PADDING = 60;
    static const int LEFT_PADDING = 30;
    static const int RIGHT_PADDING = 30;

    static const int WINDOW_HEIGHT = Board::ROWS * Board::CELL_LENGTH + TOP_PADDING + BOTTOM_PADDING;
    static const int WINDOW_WIDTH = Board::COLUMNS * Board::CELL_LENGTH + LEFT_PADDING + RIGHT_PADDING;

    static const int MENU_HEIGHT = WINDOW_HEIGHT / 2;
    static const int MENU_WIDTH = WINDOW_WIDTH / 2;
    static const Position MENU_POSITION;
    
    static const int BUTTON_HEIGHT = 50;
    static const int BUTTON_WIDTH = 200;
    static const int BUTTON_MARGIN = 20;

    static const int NUMBER_OF_OPTIONS_IN_MENU1 = 3;
    static const int NUMBER_OF_OPTIONS_IN_MENU2 = 2;
    
private:
    Timer timer;
    Board board;
    Player player;
    Leaderboard leaderboard;
    bool isMenu1Open;
    bool isMenu2Open;
    bool isLeaderboardOpen;
    bool isGameEnded;

    string enteredPlayerName;
    

public:
    Game();
    void start();
    void update();
    void end();
    void display();
    void handleNonPrintableKey(int key, int x, int y);
    void handleMouseClick(int button, int state, int x, int y);
    void handlePrintableKey(unsigned char key, int x, int y);

    Position getButtonPosition(int buttonNumber, int numberOfButtons);
    bool isMenuButton(int x, int y, int buttonNumber, int numberOfButtons);
    void drawMenu1();
    void drawMenu2();
};

#endif /* GAME_H */
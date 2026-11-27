#include "MyGame.h"
#include "helpers.h"
#include "util.h"
#include "SoundManager.h"
#include <cctype>

const Position Game::MENU_POSITION = Position(
    getCenterCoordinate(0, WINDOW_WIDTH, MENU_WIDTH),
    getCenterCoordinate(0, WINDOW_HEIGHT, MENU_HEIGHT)
);

Game::Game()
    : timer(180),
      player(board.grid),
      leaderboard("highscores.txt"),
      state(MENU_MAIN),
      playerWon(false),
      frameCounter(0),
      carMoveIntervalFrames(28)
{
    leaderboard.loadScores();
}

void Game::start()
{
    state = MENU_MAIN;
    enteredPlayerName.clear();
    statusMessage = "Welcome to Rush Hour!";
}

void Game::startNewMatch()
{
    board.reset();
    player.reset();
    player.name = enteredPlayerName.empty() ? "Player" : enteredPlayerName;
    carMoveIntervalFrames = 28;
    frameCounter = 0;
    playerWon = false;
    endReason.clear();
    statusMessage = "Role: " + player.getRole()->getRoleName() + " | Reach 100 pts in 3 mins!";
    timer.start();
    state = PLAYING;
}

void Game::endGame(bool won, const std::string& reason)
{
    if (state == GAME_OVER) return;
    state = GAME_OVER;
    playerWon = won;
    endReason = reason;
    leaderboard.addScore(player.name, player.getScore());
}

void Game::update()
{
    if (state != PLAYING)
    {
        return;
    }

    timer.update();

    if (player.getScore() >= 100)
    {
        endGame(true, "You scored 100+ points within 3 minutes!");
        return;
    }
    if (timer.isTimeUp())
    {
        endGame(player.getScore() >= 100, "Time is up (3 minutes elapsed)!");
        return;
    }
    if (!player.car.canMove())
    {
        endGame(false, "Your car ran out of fuel!");
        return;
    }
    if (player.getScore() < 0)
    {
        endGame(false, "Your score dropped below zero!");
        return;
    }

    frameCounter++;
    if (frameCounter >= carMoveIntervalFrames)
    {
        frameCounter = 0;
        board.moveCars();

        // Check if an NPC car hit the player
        if (board.hasCarAt(player.car.getCellPosition()))
        {
            player.addScore(player.getRole()->getCarPenalty());
            SoundManager::play("assets/car_hit.wav");
            statusMessage = "Traffic collision! " + Num2Str(player.getRole()->getCarPenalty()) + " pts.";
        }
    }
}

void Game::display()
{
    glClearColor(0.88f, 0.89f, 0.91f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    switch (state)
    {
        case MENU_MAIN:
            drawMainMenu();
            break;
        case MENU_ROLE:
            drawRoleMenu();
            break;
        case MENU_NAME:
            drawNameMenu();
            break;
        case LEADERBOARD:
            leaderboard.display();
            break;
        case PLAYING:
            drawHUD();
            board.display(player.isTaxiMode());
            player.car.draw();
            break;
        case MENU_SWITCH_ROLE:
            drawHUD();
            board.display(player.isTaxiMode());
            player.car.draw();
            drawSwitchRoleMenu();
            break;
        case GAME_OVER:
            drawGameOver();
            break;
    }

    glutSwapBuffers();
}

Position Game::getButtonPosition(int buttonNumber, int numberOfButtons) const
{
    const int totalHeight = numberOfButtons * BUTTON_HEIGHT + (numberOfButtons - 1) * BUTTON_MARGIN;
    return Position(
        getCenterCoordinate(MENU_POSITION.x, MENU_WIDTH, BUTTON_WIDTH),
        getCenterCoordinate(MENU_POSITION.y - 25, MENU_HEIGHT, totalHeight)
            + (numberOfButtons - buttonNumber) * (BUTTON_HEIGHT + BUTTON_MARGIN)
    );
}

bool Game::isMenuButton(int x, int y, int buttonNumber, int numberOfButtons) const
{
    Position pos = getButtonPosition(buttonNumber, numberOfButtons);
    return isInRectangle(x, y, pos.x, pos.y, BUTTON_WIDTH, BUTTON_HEIGHT);
}

void Game::drawMainMenu() const
{
    const std::string options[3] = { "     Play Game", "    Leaderboard", "       Exit" };
    DrawRoundRect(MENU_POSITION.x, MENU_POSITION.y, MENU_WIDTH, MENU_HEIGHT, colors[DARK_SLATE_GRAY], 14);
    drawBoldString(MENU_POSITION.x + 175, MENU_POSITION.y + MENU_HEIGHT - 55, "RUSH HOUR GAME", colors[GOLD]);
    DrawString(MENU_POSITION.x + 145, MENU_POSITION.y + MENU_HEIGHT - 85, "Taxi & Delivery Driving Simulator", colors[SILVER]);

    for (int i = 0; i < 3; i++)
    {
        Position pos = getButtonPosition(i + 1, 3);
        drawStringWithBackgroundColor(pos.x, pos.y, BUTTON_WIDTH, BUTTON_HEIGHT, colors[BLACK], 8, options[i], colors[WHITE]);
    }
}

void Game::drawRoleMenu() const
{
    const std::string options[3] = { "    Taxi Driver", "  Delivery Driver", "    Random Role" };
    DrawRoundRect(MENU_POSITION.x, MENU_POSITION.y, MENU_WIDTH, MENU_HEIGHT, colors[DARK_SLATE_GRAY], 14);
    drawBoldString(MENU_POSITION.x + 180, MENU_POSITION.y + MENU_HEIGHT - 55, "SELECT YOUR ROLE", colors[GOLD]);
    DrawString(MENU_POSITION.x + 125, MENU_POSITION.y + MENU_HEIGHT - 85, "Choose Taxi, Delivery, or Random Job", colors[SILVER]);

    for (int i = 0; i < 3; i++)
    {
        Position pos = getButtonPosition(i + 1, 3);
        drawStringWithBackgroundColor(pos.x, pos.y, BUTTON_WIDTH, BUTTON_HEIGHT, colors[BLACK], 8, options[i], colors[WHITE]);
    }
}

void Game::drawNameMenu() const
{
    DrawRoundRect(MENU_POSITION.x, MENU_POSITION.y, MENU_WIDTH, MENU_HEIGHT, colors[DARK_SLATE_GRAY], 14);
    drawBoldString(MENU_POSITION.x + 170, MENU_POSITION.y + MENU_HEIGHT - 55, "ENTER YOUR NAME", colors[GOLD]);
    DrawString(
        MENU_POSITION.x + 175,
        MENU_POSITION.y + MENU_HEIGHT - 90,
        "Role: " + player.getRole()->getRoleName(),
        colors[YELLOW_GREEN]
    );

    Position inputPos = getButtonPosition(1, 2);
    std::string displayStr = enteredPlayerName.empty() ? "Type name..." : enteredPlayerName + "_";
    float* textCol = enteredPlayerName.empty() ? colors[GRAY] : colors[BLACK];
    drawStringWithBackgroundColor(inputPos.x, inputPos.y, BUTTON_WIDTH, BUTTON_HEIGHT, colors[WHITE], 8, displayStr, textCol);

    Position startPos = getButtonPosition(2, 2);
    drawStringWithBackgroundColor(startPos.x, startPos.y, BUTTON_WIDTH, BUTTON_HEIGHT, colors[FOREST_GREEN], 8, "    Start Game", colors[WHITE]);
}

void Game::drawSwitchRoleMenu() const
{
    DrawRoundRect(MENU_POSITION.x, MENU_POSITION.y, MENU_WIDTH, MENU_HEIGHT, colors[DARK_SLATE_GRAY], 14);
    drawBoldString(MENU_POSITION.x + 175, MENU_POSITION.y + MENU_HEIGHT - 60, "GARAGE: SWITCH ROLE", colors[GOLD]);
    DrawString(
        MENU_POSITION.x + 145,
        MENU_POSITION.y + MENU_HEIGHT - 95,
        "Current: " + player.getRole()->getRoleName(),
        colors[WHITE]
    );

    Position btn1 = getButtonPosition(1, 2);
    drawStringWithBackgroundColor(btn1.x, btn1.y, BUTTON_WIDTH, BUTTON_HEIGHT, colors[FOREST_GREEN], 8, "  Switch & Resume", colors[WHITE]);

    Position btn2 = getButtonPosition(2, 2);
    drawStringWithBackgroundColor(btn2.x, btn2.y, BUTTON_WIDTH, BUTTON_HEIGHT, colors[CRIMSON], 8, "      Cancel", colors[WHITE]);
}

void Game::drawGameOver() const
{
    DrawRoundRect(MENU_POSITION.x, MENU_POSITION.y, MENU_WIDTH, MENU_HEIGHT, colors[DARK_SLATE_GRAY], 14);
    if (playerWon)
    {
        drawBoldString(MENU_POSITION.x + 215, MENU_POSITION.y + MENU_HEIGHT - 60, "YOU WIN!", colors[LIME_GREEN]);
    }
    else
    {
        drawBoldString(MENU_POSITION.x + 205, MENU_POSITION.y + MENU_HEIGHT - 60, "GAME OVER", colors[TOMATO]);
    }

    DrawString(MENU_POSITION.x + 110, MENU_POSITION.y + MENU_HEIGHT - 110, endReason, colors[WHITE]);
    DrawString(MENU_POSITION.x + 160, MENU_POSITION.y + MENU_HEIGHT - 155, "Player: " + player.name, colors[SILVER]);
    DrawString(MENU_POSITION.x + 160, MENU_POSITION.y + MENU_HEIGHT - 190, "Final Score: " + Num2Str(player.getScore()), colors[GOLD]);
    DrawString(MENU_POSITION.x + 160, MENU_POSITION.y + MENU_HEIGHT - 225, "Earnings: $" + Num2Str(player.getWallet()), colors[YELLOW_GREEN]);
    DrawString(MENU_POSITION.x + 160, MENU_POSITION.y + MENU_HEIGHT - 260, "Jobs Completed: " + Num2Str(player.getJobsCompleted()), colors[WHITE]);

    Position btn = getButtonPosition(2, 2);
    drawStringWithBackgroundColor(btn.x, btn.y - 20, BUTTON_WIDTH, BUTTON_HEIGHT, colors[BLACK], 8, "    Main Menu", colors[WHITE]);
}

void Game::drawHUD() const
{
    const int topY1 = WINDOW_HEIGHT - 28;
    const int topY2 = WINDOW_HEIGHT - 54;

    drawBoldString(30, topY1, "Player: " + player.name + " (" + player.getRole()->getRoleName() + ")", colors[BLACK]);
    drawBoldString(650, topY1, "Score: " + Num2Str(player.getScore()) + "/100", colors[DARK_BLUE]);
    drawBoldString(840, topY1, "Wallet: $" + Num2Str(player.getWallet()), colors[FOREST_GREEN]);
    drawBoldString(1030, topY1, "Time Left: " + Num2Str(timer.getTimeLeft()) + "s", colors[CRIMSON]);

    DrawString(30, topY2, "Status: " + statusMessage, colors[DARK_SLATE_GRAY]);
    DrawString(960, topY2, "Cars: " + Num2Str(board.getActiveCarCount()) + " | Jobs: " + Num2Str(player.getJobsCompleted()), colors[BLACK]);

    // Bottom bar: Fuel + Controls
    const int botY = 24;
    float* fuelCol = (player.car.getFuel() <= 20) ? colors[RED] : colors[BLACK];
    drawBoldString(30, botY, "Fuel: " + Num2Str(player.car.getFuel()) + "%", fuelCol);
    DrawString(200, botY, "Controls: [Arrows] Drive | [Space] Pickup/Drop | [F] Refuel ($10) | [P] Switch Role at Garage | [ESC] Quit", colors[DARK_SLATE_GRAY]);
}

void Game::handleNonPrintableKey(int key, int, int)
{
    if (state != PLAYING) return;

    Car::MoveResult res = Car::MOVED;
    if (key == GLUT_KEY_LEFT)       res = player.car.moveLeft();
    else if (key == GLUT_KEY_RIGHT) res = player.car.moveRight();
    else if (key == GLUT_KEY_UP)    res = player.car.moveUp();
    else if (key == GLUT_KEY_DOWN)  res = player.car.moveDown();
    else return;

    if (res == Car::HIT_TREE)
    {
        player.addScore(player.getRole()->getObstaclePenalty());
        SoundManager::play("assets/tree_hit.wav");
        statusMessage = "Hit a tree! " + Num2Str(player.getRole()->getObstaclePenalty()) + " pts.";
    }
    else if (res == Car::HIT_BOX)
    {
        player.addScore(player.getRole()->getObstaclePenalty());
        SoundManager::play("assets/building_hit.wav");
        statusMessage = "Hit a crate! " + Num2Str(player.getRole()->getObstaclePenalty()) + " pts.";
    }
    else if (res == Car::MOVED)
    {
        Position pos = player.car.getCellPosition();
        if (board.hasCarAt(pos))
        {
            player.addScore(player.getRole()->getCarPenalty());
            SoundManager::play("assets/car_hit.wav");
            statusMessage = "Hit another car! " + Num2Str(player.getRole()->getCarPenalty()) + " pts.";
        }
        else if (player.isTaxiMode() && board.hasWaitingPassengerAt(pos))
        {
            player.addScore(player.getRole()->getPersonPenalty());
            SoundManager::play("assets/person_hit.wav");
            statusMessage = "Hit a passenger! " + Num2Str(player.getRole()->getPersonPenalty()) + " pts.";
        }
    }

    glutPostRedisplay();
}

void Game::handlePrintableKey(unsigned char key, int, int)
{
    if (key == 27) // ESC
    {
        exit(0);
    }

    if (state == MENU_NAME)
    {
        if (key == 8) // Backspace
        {
            if (!enteredPlayerName.empty())
            {
                enteredPlayerName.pop_back();
            }
        }
        else if (key == 13) // Enter
        {
            if (!enteredPlayerName.empty())
            {
                startNewMatch();
            }
        }
        else if (std::isalnum(key) || key == ' ')
        {
            if ((int)enteredPlayerName.length() < Leaderboard::MAX_PLAYER_NAME_LENGTH)
            {
                enteredPlayerName.push_back((char)key);
            }
        }
    }
    else if (state == PLAYING)
    {
        Position pos = player.car.getCellPosition();

        if (key == ' ') // Spacebar: Pickup / Dropoff
        {
            if (!player.isCarrying())
            {
                Position dest;
                if (board.tryPickup(player.isTaxiMode(), pos, dest))
                {
                    player.setCarrying(true);
                    SoundManager::play(player.isTaxiMode() ? "assets/passenger_pickup.wav" : "assets/package_pickup.wav");
                    statusMessage = player.getRole()->performTask(true);
                }
                else
                {
                    statusMessage = player.isTaxiMode() ? "Move next to a passenger to pick up!" : "Move next to a package [P] to pick up!";
                }
            }
            else
            {
                if (board.tryDropoff(player.isTaxiMode(), pos))
                {
                    player.setCarrying(false);
                    player.addScore(player.getRole()->getDropScore());
                    player.addFare(player.getRole()->getFare());
                    player.incrementJobsCompleted();
                    SoundManager::play("assets/package_dropoff.wav");
                    statusMessage = player.getRole()->performTask(false);

                    if (player.getJobsCompleted() % 2 == 0)
                    {
                        board.addNewCar();
                        if (carMoveIntervalFrames > 10)
                        {
                            carMoveIntervalFrames -= 4;
                        }
                        statusMessage += " Traffic increased!";
                    }
                }
                else
                {
                    statusMessage = "Drop off only at the GREEN destination!";
                }
            }
        }
        else if (key == 'f' || key == 'F' || key == 'r' || key == 'R')
        {
            if (board.isNearFuelStation(pos))
            {
                if (player.refuel())
                {
                    statusMessage = "Refueled +40% (-$10)!";
                }
                else
                {
                    statusMessage = "Need $10 in wallet to refuel!";
                }
            }
            else
            {
                statusMessage = "Drive next to a red Fuel Station [F] to refuel!";
            }
        }
        else if (key == 'p' || key == 'P')
        {
            if (board.isNearGarage(pos))
            {
                if (player.isCarrying())
                {
                    statusMessage = "Complete your current drop-off before switching roles!";
                }
                else
                {
                    state = MENU_SWITCH_ROLE;
                }
            }
            else
            {
                statusMessage = "Go to the grey Garage (bottom-left) to switch roles!";
            }
        }
    }
    else if (state == MENU_SWITCH_ROLE)
    {
        if (key == 'y' || key == 'Y' || key == 13)
        {
            player.changeRole();
            statusMessage = "Switched to " + player.getRole()->getRoleName() + "!";
            state = PLAYING;
        }
        else if (key == 'n' || key == 'N')
        {
            state = PLAYING;
        }
    }
    else if (state == GAME_OVER)
    {
        if (key == 13)
        {
            start();
        }
    }

    glutPostRedisplay();
}

void Game::handleMouseClick(int button, int clickState, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON || clickState != GLUT_DOWN)
    {
        return;
    }

    y = WINDOW_HEIGHT - y;

    if (state == MENU_MAIN)
    {
        if (isMenuButton(x, y, 1, 3))
        {
            state = MENU_ROLE;
        }
        else if (isMenuButton(x, y, 2, 3))
        {
            leaderboard.loadScores();
            state = LEADERBOARD;
        }
        else if (isMenuButton(x, y, 3, 3))
        {
            exit(0);
        }
    }
    else if (state == MENU_ROLE)
    {
        if (isMenuButton(x, y, 1, 3))
        {
            player.setRole(true);
            state = MENU_NAME;
        }
        else if (isMenuButton(x, y, 2, 3))
        {
            player.setRole(false);
            state = MENU_NAME;
        }
        else if (isMenuButton(x, y, 3, 3))
        {
            bool randomTaxi = (GetRandInRange(0, 1) == 0);
            player.setRole(randomTaxi);
            state = MENU_NAME;
        }
    }
    else if (state == MENU_NAME)
    {
        if (isMenuButton(x, y, 2, 2) && !enteredPlayerName.empty())
        {
            startNewMatch();
        }
    }
    else if (state == LEADERBOARD)
    {
        if (leaderboard.isBackButton(x, y))
        {
            state = MENU_MAIN;
        }
    }
    else if (state == MENU_SWITCH_ROLE)
    {
        if (isMenuButton(x, y, 1, 2))
        {
            player.changeRole();
            statusMessage = "Switched to " + player.getRole()->getRoleName() + "!";
            state = PLAYING;
        }
        else if (isMenuButton(x, y, 2, 2))
        {
            state = PLAYING;
        }
    }
    else if (state == GAME_OVER)
    {
        Position btn = getButtonPosition(2, 2);
        if (isInRectangle(x, y, btn.x, btn.y - 20, BUTTON_WIDTH, BUTTON_HEIGHT))
        {
            start();
        }
    }

    glutPostRedisplay();
}

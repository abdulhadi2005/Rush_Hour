#include "MyGame.h"
#include "helpers.h"
#include "util.h"
#include "Board.h"
#include "Position.h"
#include <cctype>

const Position Game::MENU_POSITION = Position(
	getCenterCoordinate(0, WINDOW_WIDTH, MENU_WIDTH),
	getCenterCoordinate(0, WINDOW_HEIGHT, MENU_HEIGHT)
);

Game::Game() : timer(180), player(board.grid), leaderboard("scores.bin")
{
	isMenu1Open = false;
	isMenu2Open = false;
	isLeaderboardOpen = false;
	isGameEnded = false;
	leaderboard.loadScores();
}

void Game::start()
{
    isMenu1Open = true;
}

void Game::update()
{
	if (timer.isTimeUp())
	{
		// end();
	}
	else if (!player.car.canMove())
	{
		end();
	}
    else
    {
    	timer.update();
		// board.moveCars();
    }
}

void Game::end()
{
	if (!isGameEnded)
	{
		isGameEnded = true;
		leaderboard.addScore(player.name, player.getScore());
	}
}

void Game::display()
{
	// set the background color using function glClearColor.
	// to change the background play with the red, green and blue values below.
	// Note that r, g and b values must be in the range [0,1] where 0 means dim rid and 1 means pure red and so on.

	glClearColor(0.734375/*Red*/, 0.734375/*Green */, 0.734375/*Blue*/, 0 /*Alpha*/); // Red==Green==Blue==1 --> White Colour
	glClear(GL_COLOR_BUFFER_BIT); //Update the colors
	
	//Display Score
	if (isMenu1Open)
	{
		drawMenu1();
	}
	else if (isMenu2Open)
	{
		drawMenu2();
	}
	else if (isLeaderboardOpen)
	{
		leaderboard.display();
	}
	else if (isGameEnded)
	{
		drawBoldString( WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, "Game Ended", colors[BLACK]);
	}
	else
	{
		const int headerY = WINDOW_HEIGHT - 40;
		drawBoldString( 30, headerY, "Score: " + Num2Str(player.getScore()), colors[BLACK]);
		drawBoldString( WINDOW_WIDTH / 2 - 150, headerY, "Player Name: " + player.name, colors[BLACK]);
		drawBoldString( 1050, headerY, "Time Left: " + Num2Str(timer.getTimeLeft()), colors[BLACK]);
		drawBoldString( 30, 25, "Fuel Left: " + Num2Str(player.car.getFuel()), colors[BLACK]);
		drawBoldString( 1100, 25, "Wallet: " + Num2Str(player.getWallet()), colors[BLACK]);
		board.display();
		player.car.draw();
	}

	// Trianlge Vertices v1(300,50) , v2(500,50) , v3(400,250)
	//DrawTriangle( 300, 450 , 340, 450 , 320 , 490, colors[BLACK] ); 
	//DrawLine(int x1, int y1, int x2, int y2, int lwidth, float *color)
	//DrawLine( 550 , 50 ,  550 , 480 , 10 , colors[BLACK] );	
	// DrawCircle(50,670,10,colors[RED]);
	// DrawRoundRect(350,100,100,50,colors[LIME_GREEN],20);
	
	glutSwapBuffers(); // do not modify this line..
}

Position Game::getButtonPosition(int buttonNumber, int numberOfButtons)
{
	const int totalButtonsHeightAndMargin = numberOfButtons * BUTTON_HEIGHT + (numberOfButtons - 1) * BUTTON_MARGIN;
	return Position(
		getCenterCoordinate(MENU_POSITION.x, MENU_WIDTH, BUTTON_WIDTH),
		getCenterCoordinate(MENU_POSITION.y, MENU_HEIGHT, totalButtonsHeightAndMargin)
		+ (numberOfButtons - buttonNumber) * (BUTTON_HEIGHT + BUTTON_MARGIN)
	);
}

bool Game::isMenuButton(int x, int y, int buttonNumber, int numberOfButtons)
{
	Position buttonPosition = getButtonPosition(buttonNumber, numberOfButtons);
	return isInRectangle(x, y, buttonPosition.x, buttonPosition.y, BUTTON_WIDTH, BUTTON_HEIGHT);
}

void Game::drawMenu1()
{
	const string options[NUMBER_OF_OPTIONS_IN_MENU1] = { "Play", "Leaderboard" };
	const int totalButtonsHeightAndMargin = NUMBER_OF_OPTIONS_IN_MENU1 * BUTTON_HEIGHT + (NUMBER_OF_OPTIONS_IN_MENU1 - 1) * BUTTON_MARGIN;
	
	DrawRoundRect(MENU_POSITION.x, MENU_POSITION.y, MENU_WIDTH, MENU_HEIGHT, colors[SILVER], 0);
	drawBoldString( MENU_POSITION.x + 210, MENU_POSITION.y + MENU_HEIGHT - 40, "Enter Player's Name", colors[BLACK]);

	Position buttonPosition;
	buttonPosition = getButtonPosition(1, NUMBER_OF_OPTIONS_IN_MENU1);
	drawStringWithBackgroundColor(buttonPosition.x, buttonPosition.y, BUTTON_WIDTH, BUTTON_HEIGHT, colors[WHITE], 0, 
		enteredPlayerName, colors[BLACK]);

	for (int i = 1; i < NUMBER_OF_OPTIONS_IN_MENU1; i++)
	{
		buttonPosition = getButtonPosition(i + 1, NUMBER_OF_OPTIONS_IN_MENU1);
		drawStringWithBackgroundColor(buttonPosition.x, buttonPosition.y, BUTTON_WIDTH, BUTTON_HEIGHT, colors[BLACK], 0, 
			options[i - 1], colors[WHITE]);
	}
}

void Game::drawMenu2()
{
	const string options[NUMBER_OF_OPTIONS_IN_MENU2] = { "Taxi Driver", "Delivery Driver" };
	const int totalButtonsHeightAndMargin = NUMBER_OF_OPTIONS_IN_MENU2 * BUTTON_HEIGHT + (NUMBER_OF_OPTIONS_IN_MENU2 - 1) * BUTTON_MARGIN;
	
	DrawRoundRect(MENU_POSITION.x, MENU_POSITION.y, MENU_WIDTH, MENU_HEIGHT, colors[DARK_GRAY], 0);
	drawBoldString( MENU_POSITION.x + 260, MENU_POSITION.y + MENU_HEIGHT - 60, "Select Role", colors[BLACK]);

	Position buttonPosition;
	
	for (int i = 0; i < NUMBER_OF_OPTIONS_IN_MENU2; i++)
	{
		buttonPosition = getButtonPosition(i + 1, NUMBER_OF_OPTIONS_IN_MENU2);
		drawStringWithBackgroundColor(buttonPosition.x, buttonPosition.y, BUTTON_WIDTH, BUTTON_HEIGHT, colors[BLACK], 0, 
			options[i], colors[WHITE]);
	}
}

void Game::handleNonPrintableKey(int key, int x, int y)
{
	if (key == GLUT_KEY_LEFT /*GLUT_KEY_LEFT is constant and contains ASCII for left arrow key*/) {
		// what to do when left key is pressed...
		player.car.moveLeft();
	} 
	else if (key == GLUT_KEY_RIGHT /*GLUT_KEY_RIGHT is constant and contains ASCII for right arrow key*/) {
		player.car.moveRight();
	} 
	else if (key == GLUT_KEY_UP/*GLUT_KEY_UP is constant and contains ASCII for up arrow key*/) {
		player.car.moveUp();
	}
	else if (key == GLUT_KEY_DOWN/*GLUT_KEY_DOWN is constant and contains ASCII for down arrow key*/) {
		player.car.moveDown();
	}

	/* This function calls the Display function to redo the drawing. Whenever you need to redraw just call this function*/

	glutPostRedisplay();
}

void Game::handlePrintableKey(unsigned char key, int x, int y)
{
	if (key == 27/* Escape key ASCII*/) {
		exit(1); // exit the program when escape key is pressed.
	}
	else if (key == 8) // backspace
	{
		if (enteredPlayerName.length() > 0)
		{
			enteredPlayerName.pop_back();
		}
	}
	else if (isalpha(key) || isdigit(key) || isspace(key)) //Key for placing the bomb
	{
		if (enteredPlayerName.length() < Leaderboard::MAX_PLAYER_NAME_LENGTH)
		{
			enteredPlayerName.push_back(key);
		}
	}
	glutPostRedisplay();
}

void Game::handleMouseClick(int button, int state, int x, int y)
{
	static bool ignore = true;
	ignore = !ignore;
	if (ignore)
	{
		return;
	}

	y = WINDOW_HEIGHT - y;
	if (isMenu1Open)
	{
		// Play
		if (isMenuButton(x, y, 2, NUMBER_OF_OPTIONS_IN_MENU1))
		{
			if (button == GLUT_LEFT_BUTTON)
			{
				isMenu1Open = false;
				isMenu2Open = true;
			}
		}
		// Leaderboard
		else if (isMenuButton(x, y, 3, NUMBER_OF_OPTIONS_IN_MENU1))
		{
			if (button == GLUT_LEFT_BUTTON)
			{
				isMenu1Open = false;
				isLeaderboardOpen = true;
			}
		}
	}
	else if (isMenu2Open)
	{
		// Taxi Driver
		if (isMenuButton(x, y, 1, NUMBER_OF_OPTIONS_IN_MENU2))
		{
			if (button == GLUT_LEFT_BUTTON)
			{
				if (enteredPlayerName.length() > 0)
				{
					isMenu2Open = false;
					player.name = enteredPlayerName;
					timer.start();
				}
			}
		}
		// Delivery Driver
		else if (isMenuButton(x, y, 2, NUMBER_OF_OPTIONS_IN_MENU2))
		{
			if (button == GLUT_LEFT_BUTTON)
			{
				if (enteredPlayerName.length() > 0)
				{
					isMenu2Open = false;
					player.name = enteredPlayerName;
					timer.start();
				}
			}
		}
	}
	else if (isLeaderboardOpen)
	{
		if (leaderboard.isBackButton(x, y))
		{
			if (button == GLUT_LEFT_BUTTON)
			{
				isLeaderboardOpen = false;
				isMenu1Open = true;
			}
		}
	}

	glutPostRedisplay();
}
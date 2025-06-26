#include "Player.h"
#include "TaxiDriver.h"
#include "DeliveryDriver.h"
#include "util.h"

using namespace std;

Player::Player(Cell (*grid)[Board::COLUMNS]) : car(grid, 100)
{
    wallet = 0;
    score = 0;
    role = new TaxiDriver();
    car.setColor(colors[YELLOW]);
}

void Player::changeRole()
{
    delete role;
    if (currentRole == 0) 
    {
        role = new DeliveryDriver();
        car.setColor(colors[BLUE]); // Change to blue for delivery
        currentRole = 1; // Now we’re delivery
    } 
    else 
    {
        role = new TaxiDriver();
        car.setColor(colors[YELLOW]); // Change back to yellow for taxi
        currentRole = 0; // Now we’re taxi
    }

    // Tell us what role we switched to
    std::cout << "Role changed to " << (currentRole == 0 ? "TaxiDriver" : "DeliveryDriver") << "\n";
}

void Player::addScore(int points)
{
    score += points;
    cout << "Score: " << score << "\n";
}

void Player::refuel()
{
    if (wallet >= 5.0) 
    {
        wallet -= 5.0;
        car.refuel(20.0);
        // cout << "Fuel: " << car.getFuel() << ", Wallet: $" << wallet << "\n";
    } 
    else 
    {
        cout << "Insufficient funds to refuel!\n";
    }
}

int Player::getScore()
{
    return score;
}

double Player::getWallet()
{
    return wallet;
}

Player::~Player() 
{
    delete role;
}
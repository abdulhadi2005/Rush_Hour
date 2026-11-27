#include "Player.h"
#include "SoundManager.h"
#include "util.h"

Player::Player(Cell (*grid)[Board::COLUMNS])
    : car(grid, Car::MAX_FUEL), wallet(20), score(0), jobsCompleted(0), carrying(false), role(new TaxiDriver())
{
    car.setColor(role->getCarColor());
    car.setCellPosition(Board::PLAYER_START_CELL);
}

Player::~Player()
{
    delete role;
}

void Player::reset()
{
    wallet = 20;
    score = 0;
    jobsCompleted = 0;
    carrying = false;
    car.setFuel(Car::MAX_FUEL);
    car.setCellPosition(Board::PLAYER_START_CELL);
    car.setColor(role->getCarColor());
}

void Player::setRole(bool isTaxi)
{
    delete role;
    if (isTaxi)
    {
        role = new TaxiDriver();
    }
    else
    {
        role = new DeliveryDriver();
    }
    car.setColor(role->getCarColor());
}

void Player::changeRole()
{
    bool nextIsTaxi = !isTaxiMode();
    setRole(nextIsTaxi);
    SoundManager::play("assets/role_switch.wav");
}

bool Player::isTaxiMode() const
{
    return role->isTaxi();
}

Driver* Player::getRole() const
{
    return role;
}

void Player::addScore(int points)
{
    score += points;
}

void Player::addFare(int amount)
{
    wallet += amount;
}

bool Player::refuel()
{
    if (wallet >= REFUEL_COST)
    {
        wallet -= REFUEL_COST;
        car.refuel(REFUEL_AMOUNT);
        SoundManager::play("assets/fuel_refill.wav");
        return true;
    }
    return false;
}

int Player::getScore() const
{
    return score;
}

int Player::getWallet() const
{
    return wallet;
}

int Player::getJobsCompleted() const
{
    return jobsCompleted;
}

void Player::incrementJobsCompleted()
{
    jobsCompleted++;
}

bool Player::isCarrying() const
{
    return carrying;
}

void Player::setCarrying(bool value)
{
    carrying = value;
}

#include "Player.h"
#include <iomanip>

Player::Player() : Person()
{
    this->number = 0;
    this->matches = 0;
    this->isInjured = false;
}

Player::Player(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, int number, int matches, bool isInjured)
    : Person(id, surname, name, age, salary, contractEnd)
{
    this->number = number;
    this->matches = matches;
    this->isInjured = isInjured;
}

Player::~Player() {}

int Player::getNumber() const
{
    return this->number;
}

int Player::getMatches() const
{
    return this->matches;
}

bool Player::getIsInjured() const
{
    return this->isInjured;
}

void Player::setNumber(int number)
{
    this->number = number;
}

void Player::setMatches(int matches)
{
    this->matches = matches;
}

void Player::setIsInjured(bool status)
{
    this->isInjured = status;
}

void Player::printInfo() const
{
    Person::printInfo();                                                // печать базовых данных персоны
    std::cout << std::setw(6) << this->number
        << std::setw(6) << this->matches
        << std::setw(12) << (this->isInjured ? "Травмирован" : "Здоров");
}

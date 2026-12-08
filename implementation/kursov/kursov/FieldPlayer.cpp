#include "FieldPlayer.h"
#include <cstring>
#include <iomanip>

FieldPlayer::FieldPlayer() : Player()
{
    this->position[0] = '\0';
    this->goals = 0;
    this->assists = 0;
}

FieldPlayer::FieldPlayer(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, int number, int matches, bool isInjured,
    const char* position, int goals, int assists)
    : Player(id, surname, name, age, salary, contractEnd, number, matches, isInjured)
{
    strncpy_s(this->position, position, STR_LEN - 1);
    this->goals = goals;
    this->assists = assists;
}

FieldPlayer::~FieldPlayer() {}

int FieldPlayer::getGoals() const
{
    return this->goals;
}

int FieldPlayer::getAssists() const
{
    return this->assists;
}

const char* FieldPlayer::getPosition() const
{
    return this->position;
}

double FieldPlayer::calculateRating() const                             // формула расчета полезности полевого игрока
{
    if (this->matches == 0)
        return 0.0;
    return static_cast<double>(this->goals * 2 + this->assists) / this->matches;
}

void FieldPlayer::printInfo() const
{
    Player::printInfo();                                                // печать спортивных полей игрока
    std::cout << std::setw(15) << this->position
        << std::setw(8) << this->goals
        << std::setw(8) << this->assists
        << std::setw(10) << std::fixed << std::setprecision(2) << this->calculateRating()
        << std::endl;
}
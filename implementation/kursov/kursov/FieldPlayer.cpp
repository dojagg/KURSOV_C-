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
    this->setPosition(position);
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

void FieldPlayer::setPosition(const char* position)
{
    if (position != nullptr)
        strncpy_s(this->position, STR_LEN, position, _TRUNCATE);
    else
        this->position[0] = '\0';
}

void FieldPlayer::setGoals(int goals)
{
    this->goals = goals;
}

void FieldPlayer::setAssists(int assists)
{
    this->assists = assists;
}

Person* FieldPlayer::clone() const
{
    return new FieldPlayer(this->id, this->surname, this->name, this->age, this->salary,
        this->contractEnd, this->number, this->matches, this->isInjured,
        this->position, this->goals, this->assists);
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
    std::cout << std::setw(13) << this->position
        << std::setw(10) << this->goals
        << std::setw(7) << this->assists
        << std::fixed << std::setprecision(2) << this->calculateRating()
        << std::endl;
}

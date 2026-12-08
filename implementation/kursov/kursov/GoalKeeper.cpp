#include "Goalkeeper.h"
#include <iomanip>

Goalkeeper::Goalkeeper() : Player()
{
    this->concededGoals = 0;
    this->saves = 0;
}

Goalkeeper::Goalkeeper(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, int number, int matches, bool isInjured,
    int concededGoals, int saves)
    : Player(id, surname, name, age, salary, contractEnd, number, matches, isInjured)
{
    this->concededGoals = concededGoals;
    this->saves = saves;
}

Goalkeeper::~Goalkeeper() {}

int Goalkeeper::getConcededGoals() const
{
    return this->concededGoals;
}

int Goalkeeper::getSaves() const
{
    return this->saves;
}

double Goalkeeper::calculateRating() const                             // формула расчета надежности вратаря
{
    if (this->matches == 0)
        return 0.0;
    double score = static_cast<double>(this->saves * 10 - this->concededGoals) / this->matches;
    return (score < 0.0) ? 0.0 : score;
}

void Goalkeeper::printInfo() const
{
    Player::printInfo();                                                // печать спортивных полей игрока
    std::cout << std::setw(15) << "Вратарь"
        << std::setw(8) << this->concededGoals
        << std::setw(8) << this->saves
        << std::setw(10) << std::fixed << std::setprecision(2) << this->calculateRating()
        << std::endl;
}
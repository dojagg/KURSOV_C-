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

void Goalkeeper::setConcededGoals(int concededGoals)
{
    this->concededGoals = concededGoals;
}

void Goalkeeper::setSaves(int saves)
{
    this->saves = saves;
}

Person* Goalkeeper::clone() const
{
    return new Goalkeeper(this->id, this->surname, this->name, this->age, this->salary,
        this->contractEnd, this->number, this->matches, this->isInjured,
        this->concededGoals, this->saves);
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
    std::cout << std::setw(13) << "Вратарь"
        << std::setw(10) << this->concededGoals
        << std::setw(7) << this->saves
        << std::fixed << std::setprecision(2) << this->calculateRating()
        << std::endl;
}

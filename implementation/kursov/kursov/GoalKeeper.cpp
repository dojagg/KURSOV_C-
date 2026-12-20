#include "GoalKeeper.h"
#include "Validation.h"
#include <iomanip>

Goalkeeper::Goalkeeper() : Player()                                     // конструктор по умолчанию
{
    this->concededGoals = 0;                                            // сброс пропущенных мячей
    this->saves = 0;                                                    // сброс отраженных ударов
}

Goalkeeper::Goalkeeper(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, int number, int matches, bool isInjured,
    int concededGoals, int saves)                                       // параметризованный конструктор
    : Player(id, surname, name, age, salary, contractEnd, number, matches, isInjured)
{
    this->setConcededGoals(concededGoals);
    this->setSaves(saves);
}

Goalkeeper::Goalkeeper(const Goalkeeper& other)                        // конструктор копирования
    : Player(other)
{
    this->concededGoals = other.concededGoals;                          // пропущенные мячи
    this->saves = other.saves;                                          // отраженные удары
}

Goalkeeper::~Goalkeeper() {}                                            // деструктор вратаря

int Goalkeeper::getConcededGoals() const                                // получение пропущенных мячей
{
    return this->concededGoals;
}

int Goalkeeper::getSaves() const                                        // получение отраженных ударов
{
    return this->saves;
}

void Goalkeeper::setConcededGoals(int concededGoals)                    // установка пропущенных мячей
{
    validation::checkRange(concededGoals, 0, MAX_CONCEDED, "concededGoals");
    this->concededGoals = concededGoals;
}

void Goalkeeper::setSaves(int saves)                                    // установка отраженных ударов
{
    validation::checkRange(saves, 0, MAX_SAVES, "saves");
    this->saves = saves;
}

double Goalkeeper::calculateRating() const                              // формула расчета надежности вратаря
{
    if (this->matches == 0)
        return 0.0;
    double score = static_cast<double>(this->saves * 10 - this->concededGoals) / this->matches;
    return (score < 0.0) ? 0.0 : score;
}

void Goalkeeper::printInfo() const                                      // вывод сведений о вратаре
{
    Player::printInfo();
    std::cout << std::setw(13) << "Вратарь"
        << std::setw(10) << this->concededGoals
        << std::setw(7) << this->saves
        << std::fixed << std::setprecision(2) << this->calculateRating()
        << std::endl;
}

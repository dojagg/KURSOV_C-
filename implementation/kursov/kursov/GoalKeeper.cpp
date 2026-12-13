#include "Goalkeeper.h"
#include <iomanip>

Goalkeeper::Goalkeeper() : Player()                                     // конструктор по умолчанию
{
    this->concededGoals = 0;                                            // сброс пропущенных мячей
    this->saves = 0;                                                    // сброс отраженных ударов
}

Goalkeeper::Goalkeeper(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, int number, int matches, bool isInjured,
    int concededGoals, int saves)                                       // параметризованный конструктор
    : Player(id, surname, name, age, salary, contractEnd, number, matches, isInjured) // вызов базы
{
    this->concededGoals = concededGoals;                                // сохранение пропущенных мячей
    this->saves = saves;                                                // сохранение отраженных ударов
}

Goalkeeper::~Goalkeeper() {}                                            // деструктор вратаря

int Goalkeeper::getConcededGoals() const                                // получение пропущенных мячей
{
    return this->concededGoals;                                         // возврат значения поля
}

int Goalkeeper::getSaves() const                                        // получение отраженных ударов
{
    return this->saves;                                                 // возврат значения поля
}

void Goalkeeper::setConcededGoals(int concededGoals)                    // установка пропущенных мячей
{
    this->concededGoals = concededGoals;                                // сохранение нового значения
}

void Goalkeeper::setSaves(int saves)                                    // установка отраженных ударов
{
    this->saves = saves;                                                // сохранение нового значения
}

Person* Goalkeeper::clone() const                                       // клонирование вратаря
{
    return new Goalkeeper(this->id, this->surname, this->name, this->age, this->salary,
        this->contractEnd, this->number, this->matches, this->isInjured,
        this->concededGoals, this->saves);                              // создание полной копии
}

double Goalkeeper::calculateRating() const                              // формула расчета надежности вратаря
{
    if (this->matches == 0)
        return 0.0;                                                     // защита от деления на ноль
    double score = static_cast<double>(this->saves * 10 - this->concededGoals) / this->matches; // расчет рейтинга
    return (score < 0.0) ? 0.0 : score;                                 // рейтинг не может быть отрицательным
}

void Goalkeeper::printInfo() const                                      // вывод сведений о вратаре
{
    Player::printInfo();                                                // печать спортивных полей игрока
    std::cout << std::setw(13) << "Вратарь"                             // амплуа
        << std::setw(10) << this->concededGoals                         // пропущенные мячи
        << std::setw(7) << this->saves                                  // отраженные удары
        << std::fixed << std::setprecision(2) << this->calculateRating() // рейтинг
        << std::endl;                                                   // завершение строки таблицы
}

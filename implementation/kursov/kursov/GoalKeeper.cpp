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

Goalkeeper::Goalkeeper(const Goalkeeper& other)                        // конструктор копирования
    : Player(other)                                                     // копирование общих полей игрока
{
    this->concededGoals = other.concededGoals;                          // пропущенные мячи
    this->saves = other.saves;                                          // отраженные удары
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

std::ostream& operator<<(std::ostream& os, const Goalkeeper& player)    // вывод вратаря в поток
{
    os << static_cast<const Player&>(player)
        << std::setw(13) << ROLE_GOALKEEPER_TEXT
        << std::setw(10) << player.concededGoals
        << std::setw(7) << player.saves
        << std::fixed << std::setprecision(2) << player.calculateRating() << "\n";
    return os;
}

std::istream& operator>>(std::istream& is, Goalkeeper& player)          // ввод вратаря из потока
{
    is >> static_cast<Player&>(player);
    is >> player.concededGoals >> player.saves;
    return is;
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

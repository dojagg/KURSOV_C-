#include "FieldPlayer.h"
#include <cstring>
#include <iomanip>

FieldPlayer::FieldPlayer() : Player()                                   // конструктор по умолчанию
{
    this->position[0] = '\0';                                           // пустое амплуа
    this->goals = 0;                                                    // сброс забитых мячей
    this->assists = 0;                                                  // сброс голевых передач
}

FieldPlayer::FieldPlayer(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, int number, int matches, bool isInjured,
    const char* position, int goals, int assists)                       // параметризованный конструктор
    : Player(id, surname, name, age, salary, contractEnd, number, matches, isInjured) // вызов базы
{
    this->setPosition(position);                                        // копирование амплуа
    this->goals = goals;                                                // сохранение забитых мячей
    this->assists = assists;                                            // сохранение голевых передач
}

FieldPlayer::FieldPlayer(const FieldPlayer& other)                     // конструктор копирования
    : Player(other)                                                     // копирование общих полей игрока
{
    this->setPosition(other.position);                                  // амплуа
    this->goals = other.goals;                                          // забитые мячи
    this->assists = other.assists;                                      // голевые передачи
}

FieldPlayer::~FieldPlayer() {}                                          // деструктор полевого игрока

int FieldPlayer::getGoals() const                                       // получение забитых мячей
{
    return this->goals;                                                 // возврат значения поля
}

int FieldPlayer::getAssists() const                                     // получение голевых передач
{
    return this->assists;                                               // возврат значения поля
}

const char* FieldPlayer::getPosition() const                            // получение амплуа
{
    return this->position;                                              // возврат указателя на строку
}

void FieldPlayer::setPosition(const char* position)                     // установка амплуа
{
    if (position != nullptr)
        strncpy_s(this->position, STR_LEN, position, _TRUNCATE);        // безопасное копирование строки
    else
        this->position[0] = '\0';                                       // защита от нулевого указателя
}

void FieldPlayer::setGoals(int goals)                                   // установка забитых мячей
{
    this->goals = goals;                                                // сохранение нового значения
}

void FieldPlayer::setAssists(int assists)                               // установка голевых передач
{
    this->assists = assists;                                            // сохранение нового значения
}

std::ostream& operator<<(std::ostream& os, const FieldPlayer& player)   // вывод полевого игрока в поток
{
    os << static_cast<const Player&>(player)
        << std::setw(13) << player.position
        << std::setw(10) << player.goals
        << std::setw(7) << player.assists
        << std::fixed << std::setprecision(2) << player.calculateRating() << "\n";
    return os;
}

std::istream& operator>>(std::istream& is, FieldPlayer& player)         // ввод полевого игрока из потока
{
    is >> static_cast<Player&>(player);
    is >> std::ws;
    is.getline(player.position, STR_LEN);
    is >> player.goals >> player.assists;
    return is;
}

double FieldPlayer::calculateRating() const                             // формула расчета полезности полевого игрока
{
    if (this->matches == 0)
        return 0.0;                                                     // защита от деления на ноль
    return static_cast<double>(this->goals * 2 + this->assists) / this->matches; // расчет рейтинга
}

void FieldPlayer::printInfo() const                                     // вывод сведений о полевом игроке
{
    Player::printInfo();                                                // печать спортивных полей игрока
    std::cout << std::setw(13) << this->position                        // амплуа
        << std::setw(10) << this->goals                                 // забитые мячи
        << std::setw(7) << this->assists                                // голевые передачи
        << std::fixed << std::setprecision(2) << this->calculateRating() // рейтинг
        << std::endl;                                                   // завершение строки таблицы
}

#include "FieldPlayer.h"
#include "Validation.h"
#include <cstring>
#include <iomanip>

FieldPlayer::FieldPlayer() : Player()                                   // конструктор по умолчанию
{
    this->position[0] = '\0';                                           // пустое амплуа
    this->goals = 0;                                                    // сброс забитых м€чей
    this->assists = 0;                                                  // сброс голевых передач
}

FieldPlayer::FieldPlayer(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, int number, int matches, bool isInjured,
    const char* position, int goals, int assists)                       // параметризованный конструктор
    : Player(id, surname, name, age, salary, contractEnd, number, matches, isInjured)
{
    this->setPosition(position);
    this->setGoals(goals);
    this->setAssists(assists);
}

FieldPlayer::FieldPlayer(const FieldPlayer& other)                     // конструктор копировани€
    : Player(other)
{
    strncpy_s(this->position, other.position, _TRUNCATE);               // амплуа
    this->goals = other.goals;                                          // забитые м€чи
    this->assists = other.assists;                                      // голевые передачи
}

FieldPlayer::~FieldPlayer() {}                                          // деструктор полевого игрока

int FieldPlayer::getGoals() const                                       // получение забитых м€чей
{
    return this->goals;
}

int FieldPlayer::getAssists() const                                     // получение голевых передач
{
    return this->assists;
}

const char* FieldPlayer::getPosition() const                            // получение амплуа
{
    return this->position;
}

void FieldPlayer::setPosition(const char* position)                     // установка амплуа
{
    validation::checkPersonText(position, "position");
    strncpy_s(this->position, position, _TRUNCATE);
}

void FieldPlayer::setGoals(int goals)                                   // установка забитых м€чей
{
    validation::checkRange(goals, 0, MAX_GOALS, "goals");
    this->goals = goals;
}

void FieldPlayer::setAssists(int assists)                               // установка голевых передач
{
    validation::checkRange(assists, 0, MAX_ASSISTS, "assists");
    this->assists = assists;
}

double FieldPlayer::calculateRating() const                             // формула расчета полезности полевого игрока
{
    if (this->matches == 0)
        return 0.0;
    return static_cast<double>(this->goals * 2 + this->assists) / this->matches;
}

void FieldPlayer::printInfo() const                                     // вывод сведений о полевом игроке
{
    Player::printInfo();
    std::cout << std::setw(13) << this->position
        << std::setw(10) << this->goals
        << std::setw(7) << this->assists
        << std::fixed << std::setprecision(2) << this->calculateRating()
        << std::endl;
}

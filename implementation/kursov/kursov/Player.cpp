#include "Player.h"
#include "Validation.h"
#include <cstring>
#include <iomanip>

Player::Player() : Person()                                             // конструктор по умолчанию
{
    this->number = 0;                                                   // сброс игрового номера
    this->matches = 0;                                                  // сброс количества матчей
    this->isInjured = false;                                            // игрок здоров
}

Player::Player(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, int number, int matches, bool isInjured)   // параметризованный конструктор
    : Person(id, surname, name, age, salary, contractEnd)
{
    this->setNumber(number);
    this->setMatches(matches);
    this->setIsInjured(isInjured);
}

Player::Player(const Player& other)                                    // конструктор копирования
    : Person(other)
{
    this->number = other.number;                                        // игровой номер
    this->matches = other.matches;                                      // количество матчей
    this->isInjured = other.isInjured;                                  // статус здоровья
}

Player::~Player() {}                                                    // деструктор игрока

int Player::getNumber() const                                           // получение игрового номера
{
    return this->number;
}

int Player::getMatches() const                                          // получение количества матчей
{
    return this->matches;
}

bool Player::getIsInjured() const                                       // получение статуса здоровья
{
    return this->isInjured;
}

void Player::setNumber(int number)                                      // установка игрового номера
{
    validation::checkRange(number, MIN_NUMBER, MAX_NUMBER, "number");
    this->number = number;
}

void Player::setMatches(int matches)                                    // установка количества матчей
{
    validation::checkRange(matches, 0, MAX_MATCHES, "matches");
    this->matches = matches;
}

void Player::setIsInjured(bool status)                                  // установка статуса здоровья
{
    this->isInjured = status;
}

void Player::printInfo() const                                          // вывод общих сведений об игроке
{
    Person::printInfo();
    std::cout << std::setw(6) << this->number
        << std::setw(6) << this->matches
        << std::setw(12) << (this->isInjured ? "Травмирован" : "Здоров");
}

void Player::printHeader(bool isGoalkeeper)                             // заголовок таблицы игроков
{
    setColor(COLOR_HEADER);                                             // бирюзовая шапка таблицы
    std::cout << std::left
        << std::setw(5) << "ID"
        << std::setw(14) << "Фамилия"
        << std::setw(12) << "Имя"
        << std::setw(8) << "Возраст"
        << std::setw(12) << "Оклад (BYN)"
        << std::setw(12) << "Контракт до"
        << std::setw(6) << "Номер"
        << std::setw(6) << "Матчи"
        << std::setw(12) << "Статус"
        << std::setw(13) << "Амплуа"
        << std::setw(10) << (isGoalkeeper ? "Пропущено" : "Голы")
        << std::setw(7) << (isGoalkeeper ? "Сейвы" : "Пасы")
        << "Рейтинг"
        << "\n";
    setColor(COLOR_DEFAULT);
    for (int i = 0; i < 126; i++)
        std::cout << '-';
    std::cout << "\n";
}

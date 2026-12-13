#include "Player.h"
#include <iomanip>

Player::Player() : Person()                                             // конструктор по умолчанию
{
    this->number = 0;                                                   // сброс игрового номера
    this->matches = 0;                                                  // сброс количества матчей
    this->isInjured = false;                                            // игрок здоров
}

Player::Player(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, int number, int matches, bool isInjured)   // параметризованный конструктор
    : Person(id, surname, name, age, salary, contractEnd)               // передача общих полей в базу
{
    this->number = number;                                              // сохранение игрового номера
    this->matches = matches;                                            // сохранение числа матчей
    this->isInjured = isInjured;                                        // сохранение статуса здоровья
}

Player::~Player() {}                                                    // деструктор игрока

int Player::getNumber() const                                           // получение игрового номера
{
    return this->number;                                                // возврат значения поля
}

int Player::getMatches() const                                          // получение количества матчей
{
    return this->matches;                                               // возврат значения поля
}

bool Player::getIsInjured() const                                       // получение статуса здоровья
{
    return this->isInjured;                                             // возврат значения поля
}

void Player::setNumber(int number)                                      // установка игрового номера
{
    this->number = number;                                              // сохранение нового значения
}

void Player::setMatches(int matches)                                    // установка количества матчей
{
    this->matches = matches;                                            // сохранение нового значения
}

void Player::setIsInjured(bool status)                                  // установка статуса здоровья
{
    this->isInjured = status;                                           // сохранение нового значения
}

void Player::printInfo() const                                          // вывод общих сведений об игроке
{
    Person::printInfo();                                                // печать базовых данных персоны
    std::cout << std::setw(6) << this->number                           // игровой номер
        << std::setw(6) << this->matches                                // количество матчей
        << std::setw(12) << (this->isInjured ? "Травмирован" : "Здоров"); // статус здоровья
}

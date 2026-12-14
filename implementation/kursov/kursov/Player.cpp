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

Player::Player(const Player& other)                                    // конструктор копирования
    : Person(other)                                                     // копирование базовых полей
{
    this->number = other.number;                                        // игровой номер
    this->matches = other.matches;                                      // количество матчей
    this->isInjured = other.isInjured;                                  // статус здоровья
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

void Player::printHeader(bool isGoalkeeper)                             // заголовок таблицы игроков
{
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
    for (int i = 0; i < 126; i++)
        std::cout << '-';
    std::cout << "\n";
}

std::ostream& operator<<(std::ostream& os, const Player& player)        // вывод игрока в поток
{
    os << static_cast<const Person&>(player)
        << std::setw(6) << player.number
        << std::setw(6) << player.matches
        << std::setw(12) << (player.isInjured ? "Травмирован" : "Здоров");
    return os;
}

std::istream& operator>>(std::istream& is, Player& player)              // ввод игрока из потока
{
    is >> static_cast<Person&>(player);
    is >> player.number >> player.matches >> player.isInjured;
    return is;
}

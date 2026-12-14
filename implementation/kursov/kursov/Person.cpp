#include "Person.h"
#include <cstring>
#include <iomanip>

Person::Person()                                                        // конструктор по умолчанию
{
    this->id = 0;                                                       // сброс идентификатора
    this->age = 0;                                                      // сброс возраста
    this->salary = 0.0;                                                 // сброс заработной платы
    this->surname[0] = '\0';                                            // пустая фамилия
    this->name[0] = '\0';                                               // пустое имя
    this->contractEnd[0] = '\0';                                        // пустая дата контракта
}

Person::Person(int id, const char* surname, const char* name, int age, double salary, const char* contractEnd) // параметризованный конструктор
{
    this->id = id;                                                      // сохранение идентификатора
    this->age = age;                                                    // сохранение возраста
    this->salary = salary;                                              // сохранение заработной платы
    this->setSurname(surname);                                          // копирование фамилии
    this->setName(name);                                                // копирование имени
    this->setContractEnd(contractEnd);                                  // копирование даты контракта
}

Person::Person(const Person& other)                                     // конструктор копирования
{
    this->id = other.id;                                                // уникальный идентификационный номер
    this->age = other.age;                                              // возраст
    this->salary = other.salary;                                        // заработная плата
    this->setSurname(other.surname);                                    // фамилия
    this->setName(other.name);                                          // имя
    this->setContractEnd(other.contractEnd);                            // дата окончания контракта
}

Person::~Person() {}                                                    // виртуальный деструктор

int Person::getId() const                                               // получение идентификатора
{
    return this->id;                                                    // возврат значения поля
}

const char* Person::getSurname() const                                  // получение фамилии
{
    return this->surname;                                               // возврат указателя на строку
}

const char* Person::getName() const                                     // получение имени
{
    return this->name;                                                  // возврат указателя на строку
}

int Person::getAge() const                                              // получение возраста
{
    return this->age;                                                   // возврат значения поля
}

double Person::getSalary() const                                        // получение заработной платы
{
    return this->salary;                                                // возврат значения поля
}

const char* Person::getContractEnd() const                              // получение даты окончания контракта
{
    return this->contractEnd;                                           // возврат указателя на строку
}

void Person::setSurname(const char* surname)                            // установка фамилии
{
    if (surname != nullptr)
        strncpy_s(this->surname, STR_LEN, surname, _TRUNCATE);          // безопасное копирование строки
    else
        this->surname[0] = '\0';                                        // защита от нулевого указателя
}

void Person::setName(const char* name)                                  // установка имени
{
    if (name != nullptr)
        strncpy_s(this->name, STR_LEN, name, _TRUNCATE);                // безопасное копирование строки
    else
        this->name[0] = '\0';                                           // защита от нулевого указателя
}

void Person::setAge(int age)                                            // установка возраста
{
    this->age = age;                                                    // сохранение нового значения
}

void Person::setSalary(double salary)                                   // установка заработной платы
{
    this->salary = salary;                                              // сохранение нового значения
}

void Person::setContractEnd(const char* contractEnd)                    // установка даты окончания контракта
{
    if (contractEnd != nullptr)
        strncpy_s(this->contractEnd, STR_LEN, contractEnd, _TRUNCATE);  // безопасное копирование строки
    else
        this->contractEnd[0] = '\0';                                    // защита от нулевого указателя
}

std::ostream& operator<<(std::ostream& os, const Person& person)        // вывод базовых полей в поток
{
    os << std::left
        << std::setw(5) << person.id
        << std::setw(14) << person.surname
        << std::setw(12) << person.name
        << std::setw(8) << person.age
        << std::setw(12) << std::fixed << std::setprecision(2) << person.salary
        << std::setw(12) << person.contractEnd;
    return os;
}

std::istream& operator>>(std::istream& is, Person& person)              // ввод базовых полей из потока
{
    is >> person.id;
    is >> std::ws;
    is.getline(person.surname, STR_LEN);
    is.getline(person.name, STR_LEN);
    is >> person.age >> person.salary;
    is >> std::ws;
    is.getline(person.contractEnd, STR_LEN);
    return is;
}

void Person::printInfo() const                                          // форматированный вывод базовых сведений
{
    std::cout << std::left                                               // выравнивание по левому краю
        << std::setw(5) << this->id                                     // идентификатор
        << std::setw(14) << this->surname                               // фамилия
        << std::setw(12) << this->name                                  // имя
        << std::setw(8) << this->age                                    // возраст
        << std::setw(12) << std::fixed << std::setprecision(2) << this->salary // оклад
        << std::setw(12) << this->contractEnd;                          // контракт
}

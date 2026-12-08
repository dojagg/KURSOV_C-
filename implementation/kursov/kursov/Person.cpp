#include "Person.h"
#include <cstring>
#include <iomanip>

Person::Person()                                                        // конструктор по умолчанию
{
    this->id = 0;
    this->age = 0;
    this->salary = 0.0;
    this->surname[0] = '\0';
    this->name[0] = '\0';
    this->contractEnd[0] = '\0';
}

Person::Person(int id, const char* surname, const char* name, int age, double salary, const char* contractEnd)
{
    this->id = id;
    this->age = age;
    this->salary = salary;
    strncpy_s(this->surname, surname, STR_LEN - 1);
    strncpy_s(this->name, name, STR_LEN - 1);
    strncpy_s(this->contractEnd, contractEnd, STR_LEN - 1);
}

Person::~Person() {}                                                    // виртуальный деструктор

int Person::getId() const
{
    return this->id;
}

const char* Person::getSurname() const
{
    return this->surname;
}

const char* Person::getName() const
{
    return this->name;
}

int Person::getAge() const
{
    return this->age;
}

double Person::getSalary() const
{
    return this->salary;
}

const char* Person::getContractEnd() const
{
    return this->contractEnd;
}

void Person::printInfo() const                                          // форматированный вывод базовых сведений
{
    std::cout << std::left
        << std::setw(6) << this->id
        << std::setw(15) << this->surname
        << std::setw(15) << this->name
        << std::setw(6) << this->age
        << std::setw(12) << std::fixed << std::setprecision(2) << this->salary
        << std::setw(14) << this->contractEnd;
}
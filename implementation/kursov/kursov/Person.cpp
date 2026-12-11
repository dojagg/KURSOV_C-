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
    this->setSurname(surname);
    this->setName(name);
    this->setContractEnd(contractEnd);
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

void Person::setSurname(const char* surname)
{
    if (surname != nullptr)
        strncpy_s(this->surname, STR_LEN, surname, _TRUNCATE);
    else
        this->surname[0] = '\0';
}

void Person::setName(const char* name)
{
    if (name != nullptr)
        strncpy_s(this->name, STR_LEN, name, _TRUNCATE);
    else
        this->name[0] = '\0';
}

void Person::setAge(int age)
{
    this->age = age;
}

void Person::setSalary(double salary)
{
    this->salary = salary;
}

void Person::setContractEnd(const char* contractEnd)
{
    if (contractEnd != nullptr)
        strncpy_s(this->contractEnd, STR_LEN, contractEnd, _TRUNCATE);
    else
        this->contractEnd[0] = '\0';
}

Person* Person::clone() const                                           // клонирование объекта
{
    return new Person(this->id, this->surname, this->name, this->age, this->salary, this->contractEnd);
}

void Person::printInfo() const                                          // форматированный вывод базовых сведений
{
    std::cout << std::left
        << std::setw(5) << this->id
        << std::setw(14) << this->surname
        << std::setw(12) << this->name
        << std::setw(8) << this->age
        << std::setw(12) << std::fixed << std::setprecision(2) << this->salary
        << std::setw(12) << this->contractEnd;
}

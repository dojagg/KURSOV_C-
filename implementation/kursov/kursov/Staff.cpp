#include "Staff.h"
#include <cstring>
#include <iomanip>

Staff::Staff() : Person()
{
    this->role[0] = '\0';
    this->title[0] = '\0';
}

Staff::Staff(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, const char* role, const char* title)
    : Person(id, surname, name, age, salary, contractEnd)               // передача параметров в базовый конструктор
{
    this->setRole(role);
    this->setTitle(title);
}

Staff::~Staff() {}

const char* Staff::getRole() const
{
    return this->role;
}

const char* Staff::getTitle() const
{
    return this->title;
}

void Staff::setRole(const char* role)
{
    if (role != nullptr)
        strncpy_s(this->role, STR_LEN, role, _TRUNCATE);
    else
        this->role[0] = '\0';
}

void Staff::setTitle(const char* title)
{
    if (title != nullptr)
        strncpy_s(this->title, STR_LEN, title, _TRUNCATE);
    else
        this->title[0] = '\0';
}

Person* Staff::clone() const
{
    return new Staff(this->id, this->surname, this->name, this->age, this->salary,
        this->contractEnd, this->role, this->title);
}

void Staff::printInfo() const
{
    Person::printInfo();                                                // вызов вывода базовых полей
    std::cout << std::setw(12) << this->role
        << this->title
        << std::endl;
}

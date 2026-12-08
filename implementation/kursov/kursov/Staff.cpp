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
    strncpy_s(this->role, role, STR_LEN - 1);
    strncpy_s(this->title, title, STR_LEN - 1);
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

void Staff::printInfo() const
{
    Person::printInfo();                                                // вызов вывода базовых полей
    std::cout << std::setw(16) << this->role
        << std::setw(16) << this->title
        << std::endl;
}
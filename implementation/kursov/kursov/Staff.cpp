#include "Staff.h"
#include "Validation.h"
#include <cstring>
#include <iomanip>

Staff::Staff() : Person()                                               // конструктор по умолчанию
{
    this->role[0] = '\0';                                               // пустая категория
    this->title[0] = '\0';                                              // пустая должность
}

Staff::Staff(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, const char* role, const char* title)       // параметризованный конструктор
    : Person(id, surname, name, age, salary, contractEnd)
{
    this->setRole(role);                                                // проверка и копирование категории
    this->setTitle(title);                                              // проверка и копирование должности
}

Staff::Staff(const Staff& other)                                       // конструктор копирования
    : Person(other)
{
    strncpy_s(this->role, other.role, _TRUNCATE);                       // копирование категории
    strncpy_s(this->title, other.title, _TRUNCATE);                     // копирование должности
}

Staff::~Staff() {}                                                      // деструктор сотрудника

const char* Staff::getRole() const                                      // получение категории
{
    return this->role;
}

const char* Staff::getTitle() const                                     // получение должности
{
    return this->title;
}

void Staff::setRole(const char* role)                                   // установка категории
{
    validation::checkRole(role, "role");
    strncpy_s(this->role, role, _TRUNCATE);
}

void Staff::setTitle(const char* title)                                 // установка должности
{
    validation::checkTitleText(title, "title");
    strncpy_s(this->title, title, _TRUNCATE);
}

void Staff::printHeader()                                               // заголовок таблицы персонала
{
    std::cout << std::left
        << std::setw(5) << "ID"
        << std::setw(14) << "Фамилия"
        << std::setw(12) << "Имя"
        << std::setw(8) << "Возраст"
        << std::setw(12) << "Оклад (BYN)"
        << std::setw(12) << "Контракт до"
        << std::setw(12) << "Категория"
        << "Должность / Лицензия"
        << "\n";
    for (int i = 0; i < 99; i++)
        std::cout << '-';
    std::cout << "\n";
}

void Staff::printInfo() const                                           // вывод сведений о сотруднике
{
    Person::printInfo();
    std::cout << std::setw(12) << this->role
        << this->title
        << std::endl;
}

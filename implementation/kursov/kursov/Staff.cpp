#include "Staff.h"
#include <cstring>
#include <iomanip>

Staff::Staff() : Person()                                               // конструктор по умолчанию
{
    this->role[0] = '\0';                                               // пустая категория
    this->title[0] = '\0';                                              // пустая должность
}

Staff::Staff(int id, const char* surname, const char* name, int age, double salary,
    const char* contractEnd, const char* role, const char* title)       // параметризованный конструктор
    : Person(id, surname, name, age, salary, contractEnd)               // передача параметров в базовый конструктор
{
    this->setRole(role);                                                // копирование категории
    this->setTitle(title);                                              // копирование должности
}

Staff::~Staff() {}                                                      // деструктор сотрудника

const char* Staff::getRole() const                                      // получение категории
{
    return this->role;                                                  // возврат указателя на строку
}

const char* Staff::getTitle() const                                     // получение должности
{
    return this->title;                                                 // возврат указателя на строку
}

void Staff::setRole(const char* role)                                   // установка категории
{
    if (role != nullptr)
        strncpy_s(this->role, STR_LEN, role, _TRUNCATE);                // безопасное копирование строки
    else
        this->role[0] = '\0';                                           // защита от нулевого указателя
}

void Staff::setTitle(const char* title)                                 // установка должности
{
    if (title != nullptr)
        strncpy_s(this->title, STR_LEN, title, _TRUNCATE);              // безопасное копирование строки
    else
        this->title[0] = '\0';                                          // защита от нулевого указателя
}

Person* Staff::clone() const                                            // клонирование сотрудника
{
    return new Staff(this->id, this->surname, this->name, this->age, this->salary,
        this->contractEnd, this->role, this->title);                    // создание полной копии
}

void Staff::printInfo() const                                           // вывод сведений о сотруднике
{
    Person::printInfo();                                                // вызов вывода базовых полей
    std::cout << std::setw(12) << this->role                            // категория
        << this->title                                                  // должность
        << std::endl;                                                   // завершение строки таблицы
}

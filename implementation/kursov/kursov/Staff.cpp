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

Staff::Staff(const Staff& other)                                       // конструктор копирования
    : Person(other)                                                     // копирование базовых полей
{
    this->setRole(other.role);                                          // копирование категории
    this->setTitle(other.title);                                        // копирование должности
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

std::ostream& operator<<(std::ostream& os, const Staff& staff)          // вывод сотрудника в поток
{
    os << static_cast<const Person&>(staff)
        << std::setw(12) << staff.role
        << staff.title << "\n";
    return os;
}

std::istream& operator>>(std::istream& is, Staff& staff)                // ввод сотрудника из потока
{
    is >> static_cast<Person&>(staff);
    is.getline(staff.role, STR_LEN);
    is.getline(staff.title, STR_LEN);
    return is;
}

void Staff::printInfo() const                                           // вывод сведений о сотруднике
{
    Person::printInfo();                                                // вызов вывода базовых полей
    std::cout << std::setw(12) << this->role                            // категория
        << this->title                                                  // должность
        << std::endl;                                                   // завершение строки таблицы
}

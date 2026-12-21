#include "Person.h"
#include "Staff.h"
#include "Player.h"
#include "FieldPlayer.h"
#include "GoalKeeper.h"
#include "Exceptions.h"
#include "Validation.h"
#include <cstring>
#include <iomanip>
#include <cstdio>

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
    validation::checkId(id, "id");
    this->id = id;                                                      // сохранение идентификатора
    this->age = 0;
    this->salary = 0.0;
    this->surname[0] = '\0';
    this->name[0] = '\0';
    this->contractEnd[0] = '\0';
    this->setSurname(surname);                                          // копирование фамилии
    this->setName(name);                                                // копирование имени
    this->setAge(age);                                                  // сохранение возраста
    this->setSalary(salary);                                            // сохранение заработной платы
    this->setContractEnd(contractEnd);                                  // копирование даты контракта
}

Person::Person(const Person& other)                                     // конструктор копирования
{
    this->id = other.id;                                                // уникальный идентификационный номер
    this->age = other.age;                                              // возраст
    this->salary = other.salary;                                        // заработная плата
    strncpy_s(this->surname, other.surname, _TRUNCATE);                 // фамилия
    strncpy_s(this->name, other.name, _TRUNCATE);                       // имя
    strncpy_s(this->contractEnd, other.contractEnd, _TRUNCATE);         // дата окончания контракта
}

Person::~Person() {}                                                    // виртуальный деструктор

int Person::getId() const                                               // получение идентификатора
{
    return this->id;
}

const char* Person::getSurname() const                                  // получение фамилии
{
    return this->surname;
}

const char* Person::getName() const                                     // получение имени
{
    return this->name;
}

int Person::getAge() const                                              // получение возраста
{
    return this->age;
}

double Person::getSalary() const                                        // получение заработной платы
{
    return this->salary;
}

const char* Person::getContractEnd() const                              // получение даты окончания контракта
{
    return this->contractEnd;
}

void Person::setSurname(const char* surname)                            // установка фамилии
{
    validation::checkPersonText(surname, "surname");
    strncpy_s(this->surname, surname, _TRUNCATE);
}

void Person::setName(const char* name)                                  // установка имени
{
    validation::checkPersonText(name, "name");
    strncpy_s(this->name, name, _TRUNCATE);
}

void Person::setAge(int age)                                            // установка возраста
{
    validation::checkAge(age, "age");
    this->age = age;
}

void Person::setSalary(double salary)                                   // установка заработной платы
{
    validation::checkSalary(salary, "salary");
    this->salary = salary;
}

void Person::setContractEnd(const char* contractEnd)                    // установка даты окончания контракта
{
    validation::checkDate(contractEnd, "contractEnd");
    strncpy_s(this->contractEnd, contractEnd, _TRUNCATE);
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

// Ширины колонок текстовой таблицы: колонки разделены пробелами, как в match_squad.txt
static const int WIDTH_ID = 5;
static const int WIDTH_SURNAME = 14;
static const int WIDTH_NAME = 12;
static const int WIDTH_AGE = 8;
static const int WIDTH_SALARY = 12;
static const int WIDTH_CONTRACT = 12;
static const int WIDTH_ROLE = 13;                                       // категория сотрудника или амплуа игрока
static const int WIDTH_NUMBER = 6;                                      // только игроки
static const int WIDTH_MATCHES = 6;                                     // только игроки
static const int WIDTH_INJURED = 2;                                     // только игроки
static const int WIDTH_STAT1 = 10;                                      // голы / пропущенные мячи
// последняя колонка (должность, передачи, сейвы) — остаток строки без фиксированной ширины

static void trimInPlace(char* text)                                     // обрезка пробелов по краям колонки
{
    size_t start = 0;
    while (text[start] == ' ')
        start++;
    size_t length = strlen(text);
    while (length > start && text[length - 1] == ' ')
        length--;
    size_t newLength = length - start;
    memmove(text, text + start, newLength);
    text[newLength] = '\0';
}

static void readStreamColumn(std::istream& is, int width, char* buffer, int size) // колонка фиксированной ширины напрямую из потока
{
    int i = 0;
    for (int p = 0; p < width; p++)
    {
        char c = 0;
        if (!is.get(c))
            break;
        if (i < size - 1)
            buffer[i++] = c;
    }
    buffer[i] = '\0';
    trimInPlace(buffer);
}

static void readStreamRest(std::istream& is, char* buffer, int size)    // последняя колонка — остаток строки
{
    if (!is.getline(buffer, size))
    {
        is.clear();
        buffer[0] = '\0';
    }
    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\r')
        buffer[length - 1] = '\0';                                      // удаление возврата каретки
    trimInPlace(buffer);
}

static int readStreamInt(std::istream& is, int width, int minVal, int maxVal, const char* field) // числовая колонка из потока
{
    char buffer[64] = {};
    readStreamColumn(is, width, buffer, sizeof(buffer));
    return validation::parseInt(buffer, minVal, maxVal, field);
}

static double readStreamDouble(std::istream& is, int width, const char* field) // дробная колонка из потока
{
    char buffer[64] = {};
    readStreamColumn(is, width, buffer, sizeof(buffer));
    return validation::parseDouble(buffer, true, field);
}

static void writeBaseColumns(std::ostream& os, const Person& person)    // запись общих колонок персоны
{
    os << std::left << std::setw(WIDTH_ID) << person.getId()
        << std::setw(WIDTH_SURNAME) << person.getSurname()
        << std::setw(WIDTH_NAME) << person.getName()
        << std::setw(WIDTH_AGE) << person.getAge()
        << std::setw(WIDTH_SALARY) << std::fixed << std::setprecision(2) << person.getSalary()
        << std::setw(WIDTH_CONTRACT) << person.getContractEnd();
}

static void readBaseColumns(std::istream& is, int& id, char* surname, char* name, // чтение общих колонок из потока
    int& age, double& salary, char* contractEnd)
{
    id = readStreamInt(is, WIDTH_ID, 1, MAX_ID, "id");
    readStreamColumn(is, WIDTH_SURNAME, surname, STR_LEN);
    readStreamColumn(is, WIDTH_NAME, name, STR_LEN);
    age = readStreamInt(is, WIDTH_AGE, MIN_AGE, MAX_AGE, "age");
    salary = readStreamDouble(is, WIDTH_SALARY, "salary");
    readStreamColumn(is, WIDTH_CONTRACT, contractEnd, STR_LEN);
}

std::ostream& operator<<(std::ostream& os, const Staff& staff)          // сериализация сотрудника в строку таблицы
{
    writeBaseColumns(os, staff);
    os << std::left << std::setw(WIDTH_ROLE) << staff.getRole() << staff.getTitle();
    return os;
}

std::ostream& operator<<(std::ostream& os, const FieldPlayer& player)   // сериализация полевого игрока
{
    writeBaseColumns(os, player);
    os << std::left << std::setw(WIDTH_ROLE) << player.getPosition()
        << std::setw(WIDTH_NUMBER) << player.getNumber()
        << std::setw(WIDTH_MATCHES) << player.getMatches()
        << std::setw(WIDTH_INJURED) << (player.getIsInjured() ? 1 : 0)
        << std::setw(WIDTH_STAT1) << player.getGoals() << player.getAssists();
    return os;
}

std::ostream& operator<<(std::ostream& os, const Goalkeeper& player)    // сериализация вратаря
{
    writeBaseColumns(os, player);
    os << std::left << std::setw(WIDTH_ROLE) << ROLE_GOALKEEPER_TEXT
        << std::setw(WIDTH_NUMBER) << player.getNumber()
        << std::setw(WIDTH_MATCHES) << player.getMatches()
        << std::setw(WIDTH_INJURED) << (player.getIsInjured() ? 1 : 0)
        << std::setw(WIDTH_STAT1) << player.getConcededGoals() << player.getSaves();
    return os;
}

std::ostream& operator<<(std::ostream& os, Person* const& person)       // сериализация указателя на персону
{
    if (person == nullptr)
        throw InputException(INPUT_NULL_ARGUMENT, "Нельзя записать пустой указатель", "person");
    const Staff* staff = dynamic_cast<const Staff*>(person);
    if (staff != nullptr)
        return os << *staff;
    const FieldPlayer* fieldPlayer = dynamic_cast<const FieldPlayer*>(person);
    if (fieldPlayer != nullptr)
        return os << *fieldPlayer;
    const Goalkeeper* goalkeeper = dynamic_cast<const Goalkeeper*>(person);
    if (goalkeeper != nullptr)
        return os << *goalkeeper;
    throw InputException(INPUT_INVALID_FORMAT, "Неизвестный тип записи", "person");
}

std::istream& operator>>(std::istream& is, Person*& person)             // чтение записи напрямую из потока по колонкам
{
    person = nullptr;
    int id = 0;
    int age = 0;
    double salary = 0.0;
    char surname[STR_LEN] = {};
    char name[STR_LEN] = {};
    char contractEnd[STR_LEN] = {};
    char role[STR_LEN] = {};
    readBaseColumns(is, id, surname, name, age, salary, contractEnd);
    readStreamColumn(is, WIDTH_ROLE, role, STR_LEN);

    if (strcmp(role, ROLE_MANAGEMENT_TEXT) == 0 || strcmp(role, ROLE_COACH_TEXT) == 0)
    {
        char title[STR_LEN] = {};
        readStreamRest(is, title, STR_LEN);
        person = new Staff(id, surname, name, age, salary, contractEnd, role, title);
        return is;
    }

    int number = readStreamInt(is, WIDTH_NUMBER, MIN_NUMBER, MAX_NUMBER, "number");
    int matches = readStreamInt(is, WIDTH_MATCHES, 0, MAX_MATCHES, "matches");
    bool isInjured = readStreamInt(is, WIDTH_INJURED, 0, 1, "isInjured") != 0;
    int stat1 = readStreamInt(is, WIDTH_STAT1, 0, MAX_SAVES, "stat1");
    char stat2Text[64] = {};
    readStreamRest(is, stat2Text, sizeof(stat2Text));
    int stat2 = validation::parseInt(stat2Text, 0, MAX_SAVES, "stat2");

    if (strcmp(role, ROLE_GOALKEEPER_TEXT) == 0)
        person = new Goalkeeper(id, surname, name, age, salary, contractEnd,
            number, matches, isInjured, stat1, stat2);
    else
        person = new FieldPlayer(id, surname, name, age, salary, contractEnd,
            number, matches, isInjured, role, stat1, stat2);
    return is;
}

std::istream& operator>>(std::istream& is, Staff& staff)                // чтение сотрудника
{
    Person* parsed = nullptr;
    is >> parsed;                                                       // перегрузка ввода для указателя
    if (parsed == nullptr)
        return is;
    Staff* casted = dynamic_cast<Staff*>(parsed);
    if (casted == nullptr)
    {
        delete parsed;
        throw InputException(INPUT_INVALID_FORMAT, "Ожидалась запись сотрудника", "record");
    }
    staff = *casted;
    delete parsed;
    return is;
}

std::istream& operator>>(std::istream& is, FieldPlayer& player)         // чтение полевого игрока
{
    Person* parsed = nullptr;
    is >> parsed;
    if (parsed == nullptr)
        return is;
    FieldPlayer* casted = dynamic_cast<FieldPlayer*>(parsed);
    if (casted == nullptr)
    {
        delete parsed;
        throw InputException(INPUT_INVALID_FORMAT, "Ожидалась запись полевого игрока", "record");
    }
    player = *casted;
    delete parsed;
    return is;
}

std::istream& operator>>(std::istream& is, Goalkeeper& player)          // чтение вратаря
{
    Person* parsed = nullptr;
    is >> parsed;
    if (parsed == nullptr)
        return is;
    Goalkeeper* casted = dynamic_cast<Goalkeeper*>(parsed);
    if (casted == nullptr)
    {
        delete parsed;
        throw InputException(INPUT_INVALID_FORMAT, "Ожидалась запись вратаря", "record");
    }
    player = *casted;
    delete parsed;
    return is;
}

#include "Person.h"
#include "Staff.h"
#include "Player.h"
#include "FieldPlayer.h"
#include "GoalKeeper.h"
#include "File.h"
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

namespace
{
    void writeBaseFields(std::ostream& os, const Person& person)        // запись общих полей персоны
    {
        os << person.getId() << ';'
            << person.getSurname() << ';'
            << person.getName() << ';'
            << person.getAge() << ';'
            << std::fixed << std::setprecision(2) << person.getSalary() << ';'
            << person.getContractEnd();
    }

    void writePlayerFields(std::ostream& os, const Player& player)      // запись общих полей игрока
    {
        os << ';' << player.getNumber()
            << ';' << player.getMatches()
            << ';' << (player.getIsInjured() ? 1 : 0);
    }

    const int MAX_RECORD_FIELDS = 16;                                   // максимум полей в текстовой записи

    struct RecordFields                                                 // результат разбора строки записи
    {
        char* items[MAX_RECORD_FIELDS];
        int count;
    };

    void splitRecord(char* line, RecordFields& fields)                  // разбор строки по разделителю ';'
    {
        fields.count = 0;
        char* current = line;
        while (true)
        {
            if (fields.count >= MAX_RECORD_FIELDS)
                throw InputException(INPUT_INVALID_FORMAT, "Слишком много полей в записи", "record");
            fields.items[fields.count++] = current;
            char* separator = strchr(current, ';');
            if (separator == nullptr)
                break;
            *separator = '\0';
            current = separator + 1;
        }
    }

    void requireFieldCount(const RecordFields& fields, int expected)    // проверка числа полей записи
    {
        if (fields.count != expected)
            throw InputException(INPUT_INVALID_FORMAT, "Неверное количество полей в записи", "record");
    }

    bool readRecordLine(std::istream& is, char* line, int size)         // чтение непустой строки записи
    {
        while (true)
        {
            if (!is.getline(line, size))
            {
                if (is.eof() && is.gcount() == 0)
                    return false;
                is.clear();
                is.ignore(1024, '\n');
                throw InputException(INPUT_TOO_LONG, "Слишком длинная строка записи", "record");
            }
            size_t length = strlen(line);
            if (length > 0 && line[length - 1] == '\r')
                line[length - 1] = '\0';
            if (line[0] != '\0')
                return true;
        }
    }

    int parseIntField(const char* value, int minVal, int maxVal, const char* field) // чтение целого поля
    {
        return validation::parseInt(value, minVal, maxVal, field);
    }

    int parseInjuredField(const char* value)                            // чтение признака травмы
    {
        int result = validation::parseInt(value, 0, 1, "isInjured");
        return result;
    }

    Person* parsePersonRecord(char* line, const char* expectedTag)      // разбор одной текстовой записи
    {
        RecordFields fields = {};
        splitRecord(line, fields);
        if (fields.count < 1)
            throw InputException(INPUT_INVALID_FORMAT, "Пустая запись", "record");

        const char* tag = fields.items[0];
        if (expectedTag != nullptr && strcmp(tag, expectedTag) != 0)
            throw InputException(INPUT_INVALID_FORMAT, "Неожиданный тип записи", "record");

        if (strcmp(tag, "P") == 0)
        {
            requireFieldCount(fields, 7);
            int id = parseIntField(fields.items[1], 1, MAX_ID, "id");
            int age = parseIntField(fields.items[4], MIN_AGE, MAX_AGE, "age");
            double salary = validation::parseDouble(fields.items[5], true, "salary");
            return new Person(id, fields.items[2], fields.items[3], age, salary, fields.items[6]);
        }
        if (strcmp(tag, "S") == 0)
        {
            requireFieldCount(fields, 9);
            int id = parseIntField(fields.items[1], 1, MAX_ID, "id");
            int age = parseIntField(fields.items[4], MIN_AGE, MAX_AGE, "age");
            double salary = validation::parseDouble(fields.items[5], true, "salary");
            return new Staff(id, fields.items[2], fields.items[3], age, salary, fields.items[6], fields.items[7], fields.items[8]);
        }
        if (strcmp(tag, "F") == 0)
        {
            requireFieldCount(fields, 13);
            int id = parseIntField(fields.items[1], 1, MAX_ID, "id");
            int age = parseIntField(fields.items[4], MIN_AGE, MAX_AGE, "age");
            double salary = validation::parseDouble(fields.items[5], true, "salary");
            int number = parseIntField(fields.items[7], MIN_NUMBER, MAX_NUMBER, "number");
            int matches = parseIntField(fields.items[8], 0, MAX_MATCHES, "matches");
            bool isInjured = parseInjuredField(fields.items[9]) != 0;
            int goals = parseIntField(fields.items[11], 0, MAX_GOALS, "goals");
            int assists = parseIntField(fields.items[12], 0, MAX_ASSISTS, "assists");
            return new FieldPlayer(id, fields.items[2], fields.items[3], age, salary, fields.items[6],
                number, matches, isInjured, fields.items[10], goals, assists);
        }
        if (strcmp(tag, "G") == 0)
        {
            requireFieldCount(fields, 12);
            int id = parseIntField(fields.items[1], 1, MAX_ID, "id");
            int age = parseIntField(fields.items[4], MIN_AGE, MAX_AGE, "age");
            double salary = validation::parseDouble(fields.items[5], true, "salary");
            int number = parseIntField(fields.items[7], MIN_NUMBER, MAX_NUMBER, "number");
            int matches = parseIntField(fields.items[8], 0, MAX_MATCHES, "matches");
            bool isInjured = parseInjuredField(fields.items[9]) != 0;
            int conceded = parseIntField(fields.items[10], 0, MAX_CONCEDED, "concededGoals");
            int saves = parseIntField(fields.items[11], 0, MAX_SAVES, "saves");
            return new Goalkeeper(id, fields.items[2], fields.items[3], age, salary, fields.items[6],
                number, matches, isInjured, conceded, saves);
        }

        throw InputException(INPUT_INVALID_FORMAT, "Неизвестный тип записи", "record");
    }

    template <class T>
    T* parseExpectedRecord(std::istream& is, const char* tag)           // чтение записи ожидаемого типа
    {
        char line[1024];
        if (!readRecordLine(is, line, sizeof(line)))
        {
            is.setstate(std::ios::failbit);
            return nullptr;
        }
        Person* parsed = parsePersonRecord(line, tag);
        T* casted = dynamic_cast<T*>(parsed);
        if (casted == nullptr)
        {
            delete parsed;
            throw InputException(INPUT_INVALID_FORMAT, "Неожиданный тип объекта", "record");
        }
        return casted;
    }
}

std::ostream& operator<<(std::ostream& os, const Person& person)        // сериализация базовой персоны
{
    os << "P;";
    writeBaseFields(os, person);
    return os;
}

std::ostream& operator<<(std::ostream& os, const Staff& staff)          // сериализация сотрудника
{
    os << "S;";
    writeBaseFields(os, staff);
    os << ';' << staff.getRole() << ';' << staff.getTitle();
    return os;
}

std::ostream& operator<<(std::ostream& os, const Player& player)        // сериализация общих полей игрока
{
    os << "PL;";
    writeBaseFields(os, player);
    writePlayerFields(os, player);
    return os;
}

std::ostream& operator<<(std::ostream& os, const FieldPlayer& player)   // сериализация полевого игрока
{
    os << "F;";
    writeBaseFields(os, player);
    writePlayerFields(os, player);
    os << ';' << player.getPosition() << ';' << player.getGoals() << ';' << player.getAssists();
    return os;
}

std::ostream& operator<<(std::ostream& os, const Goalkeeper& player)    // сериализация вратаря
{
    os << "G;";
    writeBaseFields(os, player);
    writePlayerFields(os, player);
    os << ';' << player.getConcededGoals() << ';' << player.getSaves();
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
    return os << *person;
}

std::istream& operator>>(std::istream& is, Person& person)              // чтение базовой персоны
{
    Person* parsed = parseExpectedRecord<Person>(is, "P");
    if (parsed != nullptr)
    {
        person = *parsed;
        delete parsed;
    }
    return is;
}

std::istream& operator>>(std::istream& is, Staff& staff)                // чтение сотрудника
{
    Staff* parsed = parseExpectedRecord<Staff>(is, "S");
    if (parsed != nullptr)
    {
        staff = *parsed;
        delete parsed;
    }
    return is;
}

std::istream& operator>>(std::istream& is, Player& player)              // чтение общих полей игрока
{
    char line[1024];
    if (!readRecordLine(is, line, sizeof(line)))
    {
        is.setstate(std::ios::failbit);
        return is;
    }

    RecordFields fields = {};
    splitRecord(line, fields);
    if (fields.count < 1 || strcmp(fields.items[0], "PL") != 0)
        throw InputException(INPUT_INVALID_FORMAT, "Ожидалась запись игрока", "record");
    requireFieldCount(fields, 10);

    int id = parseIntField(fields.items[1], 1, MAX_ID, "id");
    int age = parseIntField(fields.items[4], MIN_AGE, MAX_AGE, "age");
    double salary = validation::parseDouble(fields.items[5], true, "salary");
    int number = parseIntField(fields.items[7], MIN_NUMBER, MAX_NUMBER, "number");
    int matches = parseIntField(fields.items[8], 0, MAX_MATCHES, "matches");
    bool isInjured = parseInjuredField(fields.items[9]) != 0;

    Person base(id, fields.items[2], fields.items[3], age, salary, fields.items[6]);
    static_cast<Person&>(player) = base;
    player.setNumber(number);
    player.setMatches(matches);
    player.setIsInjured(isInjured);
    return is;
}

std::istream& operator>>(std::istream& is, FieldPlayer& player)         // чтение полевого игрока
{
    FieldPlayer* parsed = parseExpectedRecord<FieldPlayer>(is, "F");
    if (parsed != nullptr)
    {
        player = *parsed;
        delete parsed;
    }
    return is;
}

std::istream& operator>>(std::istream& is, Goalkeeper& player)          // чтение вратаря
{
    Goalkeeper* parsed = parseExpectedRecord<Goalkeeper>(is, "G");
    if (parsed != nullptr)
    {
        player = *parsed;
        delete parsed;
    }
    return is;
}

std::istream& operator>>(std::istream& is, Person*& person)             // чтение указателя на персону
{
    person = nullptr;
    char line[1024];
    if (!readRecordLine(is, line, sizeof(line)))
    {
        is.setstate(std::ios::failbit);
        return is;
    }
    person = parsePersonRecord(line, nullptr);
    return is;
}

namespace
{
    struct PersonBinaryRecord                                          // бинарная запись базовой персоны
    {
        int id;
        char surname[STR_LEN];
        char name[STR_LEN];
        int age;
        double salary;
        char contract_end[STR_LEN];
    };

    void copyFixed(char* destination, int size, const char* source)     // копирование строки в фиксированный буфер
    {
        strncpy_s(destination, size, source, _TRUNCATE);
    }
}

void BinaryIO<Person*>::write(std::ostream& os, Person* const& value)  // бинарная запись персоны
{
    if (value == nullptr)
        throw InputException(INPUT_NULL_ARGUMENT, "Нельзя записать пустой указатель", "person");

    const Staff* staff = dynamic_cast<const Staff*>(value);
    if (staff != nullptr)
    {
        char tag = 'S';
        os.write(&tag, 1);
        StaffRecord record = {};
        record.person_id = staff->getId();
        copyFixed(record.surname, STR_LEN, staff->getSurname());
        copyFixed(record.name, STR_LEN, staff->getName());
        record.age = staff->getAge();
        record.salary = staff->getSalary();
        copyFixed(record.contract_end, STR_LEN, staff->getContractEnd());
        record.role = (strcmp(staff->getRole(), ROLE_MANAGEMENT_TEXT) == 0) ? ROLE_MANAGEMENT : ROLE_COACH;
        copyFixed(record.title, STR_LEN, staff->getTitle());
        os.write(reinterpret_cast<const char*>(&record), sizeof(record));
        return;
    }

    const FieldPlayer* fieldPlayer = dynamic_cast<const FieldPlayer*>(value);
    if (fieldPlayer != nullptr)
    {
        char tag = 'F';
        os.write(&tag, 1);
        PlayerRecord record = {};
        record.person_id = fieldPlayer->getId();
        copyFixed(record.surname, STR_LEN, fieldPlayer->getSurname());
        copyFixed(record.name, STR_LEN, fieldPlayer->getName());
        record.age = fieldPlayer->getAge();
        record.salary = fieldPlayer->getSalary();
        copyFixed(record.contract_end, STR_LEN, fieldPlayer->getContractEnd());
        record.number = fieldPlayer->getNumber();
        record.role = ROLE_FIELD_PLAYER;
        record.matches_played = fieldPlayer->getMatches();
        record.goals = fieldPlayer->getGoals();
        record.assists = fieldPlayer->getAssists();
        record.is_injured = fieldPlayer->getIsInjured();
        copyFixed(record.position, STR_LEN, fieldPlayer->getPosition());
        os.write(reinterpret_cast<const char*>(&record), sizeof(record));
        return;
    }

    const Goalkeeper* goalkeeper = dynamic_cast<const Goalkeeper*>(value);
    if (goalkeeper != nullptr)
    {
        char tag = 'G';
        os.write(&tag, 1);
        PlayerRecord record = {};
        record.person_id = goalkeeper->getId();
        copyFixed(record.surname, STR_LEN, goalkeeper->getSurname());
        copyFixed(record.name, STR_LEN, goalkeeper->getName());
        record.age = goalkeeper->getAge();
        record.salary = goalkeeper->getSalary();
        copyFixed(record.contract_end, STR_LEN, goalkeeper->getContractEnd());
        record.number = goalkeeper->getNumber();
        record.role = ROLE_GOALKEEPER;
        record.matches_played = goalkeeper->getMatches();
        record.conceded_goals = goalkeeper->getConcededGoals();
        record.saves = goalkeeper->getSaves();
        record.is_injured = goalkeeper->getIsInjured();
        copyFixed(record.position, STR_LEN, ROLE_GOALKEEPER_TEXT);
        os.write(reinterpret_cast<const char*>(&record), sizeof(record));
        return;
    }

    char tag = 'P';
    os.write(&tag, 1);
    PersonBinaryRecord record = {};
    record.id = value->getId();
    copyFixed(record.surname, STR_LEN, value->getSurname());
    copyFixed(record.name, STR_LEN, value->getName());
    record.age = value->getAge();
    record.salary = value->getSalary();
    copyFixed(record.contract_end, STR_LEN, value->getContractEnd());
    os.write(reinterpret_cast<const char*>(&record), sizeof(record));
}

void BinaryIO<Person*>::read(std::istream& is, Person*& value)         // бинарное чтение персоны
{
    value = nullptr;
    char tag = 0;
    is.read(&tag, 1);
    if (!is)
        throw InputException(INPUT_INVALID_FORMAT, "Неполная запись в бинарном файле", "record");

    if (tag == 'S')
    {
        StaffRecord record = {};
        is.read(reinterpret_cast<char*>(&record), sizeof(record));
        if (!is)
            throw InputException(INPUT_INVALID_FORMAT, "Неполная запись сотрудника", "record");
        record.surname[STR_LEN - 1] = '\0';
        record.name[STR_LEN - 1] = '\0';
        record.contract_end[STR_LEN - 1] = '\0';
        record.title[STR_LEN - 1] = '\0';
        if (record.role != ROLE_MANAGEMENT && record.role != ROLE_COACH)
            throw InputException(INPUT_INVALID_ROLE, "Недопустимая роль сотрудника", "role");
        const char* role = (record.role == ROLE_MANAGEMENT) ? ROLE_MANAGEMENT_TEXT : ROLE_COACH_TEXT;
        value = new Staff(record.person_id, record.surname, record.name, record.age,
            record.salary, record.contract_end, role, record.title);
        return;
    }

    if (tag == 'F' || tag == 'G')
    {
        PlayerRecord record = {};
        is.read(reinterpret_cast<char*>(&record), sizeof(record));
        if (!is)
            throw InputException(INPUT_INVALID_FORMAT, "Неполная запись игрока", "record");
        record.surname[STR_LEN - 1] = '\0';
        record.name[STR_LEN - 1] = '\0';
        record.contract_end[STR_LEN - 1] = '\0';
        record.position[STR_LEN - 1] = '\0';

        if (tag == 'F')
        {
            if (record.role != ROLE_FIELD_PLAYER)
                throw InputException(INPUT_INVALID_ROLE, "Недопустимая роль полевого игрока", "role");
            value = new FieldPlayer(record.person_id, record.surname, record.name, record.age,
                record.salary, record.contract_end, record.number, record.matches_played,
                record.is_injured, record.position, record.goals, record.assists);
        }
        else
        {
            if (record.role != ROLE_GOALKEEPER)
                throw InputException(INPUT_INVALID_ROLE, "Недопустимая роль вратаря", "role");
            value = new Goalkeeper(record.person_id, record.surname, record.name, record.age,
                record.salary, record.contract_end, record.number, record.matches_played,
                record.is_injured, record.conceded_goals, record.saves);
        }
        return;
    }

    if (tag == 'P')
    {
        PersonBinaryRecord record = {};
        is.read(reinterpret_cast<char*>(&record), sizeof(record));
        if (!is)
            throw InputException(INPUT_INVALID_FORMAT, "Неполная запись персоны", "record");
        record.surname[STR_LEN - 1] = '\0';
        record.name[STR_LEN - 1] = '\0';
        record.contract_end[STR_LEN - 1] = '\0';
        value = new Person(record.id, record.surname, record.name, record.age,
            record.salary, record.contract_end);
        return;
    }

    throw InputException(INPUT_INVALID_FORMAT, "Неизвестный тип бинарной записи", "record");
}

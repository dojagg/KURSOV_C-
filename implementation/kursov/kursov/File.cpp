#pragma once
#include "File.h"
#include "Person.h"
#include "Staff.h"
#include "FieldPlayer.h"
#include "GoalKeeper.h"

template <class T>
File<T>::File(const char* name)                                         // инициализация имени файла
{
    this->fileName[0] = '\0';
    if (name != nullptr)
        strncpy_s(this->fileName, name, _TRUNCATE);
}

template <class T>
File<T>::~File() {}                                                     // виртуальный деструктор

template <class T>
const char* File<T>::getFileName() const noexcept                       // возврат имени файла
{
    return this->fileName;
}

template <class T>
void FileTxt<T>::load(Queue<T>& list) const                             // загрузка записей через operator>>
{
    std::ifstream in(this->fileName);
    if (!in.is_open())
        throw FileException(FILE_OPEN, "Не удалось открыть текстовый файл", this->fileName);

    while (true)
    {
        int next = in.peek();
        if (next == std::char_traits<char>::eof())
            break;
        if (next == '\n' || next == '\r')
        {
            in.get();
            continue;
        }

        T value = T();
        try
        {
            in >> value;
        }
        catch (const InputException& error)
        {
            throw FileException(FILE_FORMAT, error.what(), this->fileName);
        }

        if (!in)
        {
            if (in.eof())
                break;
            throw FileException(FILE_FORMAT, "Ошибка формата текстового файла", this->fileName);
        }
        list.push_back(value);
    }
    in.close();
}

template <class T>
void FileTxt<T>::save(const Queue<T>& list) const                       // сохранение записей через operator<<
{
    std::ofstream out(this->fileName, std::ios::trunc);
    if (!out.is_open())
        throw FileException(FILE_OPEN, "Не удалось открыть текстовый файл для записи", this->fileName);

    for (QueueIterator<T> it = list.begin(); it != list.end(); ++it)
    {
        try
        {
            out << *it << '\n';
        }
        catch (const InputException& error)
        {
            throw FileException(FILE_FORMAT, error.what(), this->fileName);
        }
        if (!out)
            throw FileException(FILE_WRITE, "Ошибка записи текстового файла", this->fileName);
    }
    out.close();
}


template <class T>
void FileBin<T>::load(Queue<T>& list) const                             // загрузка записей 
{
    std::ifstream in(this->fileName, std::ios::binary);
    if (!in.is_open())
        throw FileException(FILE_OPEN, "Не удалось открыть бинарный файл", this->fileName);

    while (true)
    {
        int next = in.peek();
        if (next == std::char_traits<char>::eof())
            break;

        T value = T();
        in.read(reinterpret_cast<char*>(&value), sizeof(T));
        if (!in)
            throw FileException(FILE_READ, "Ошибка чтения бинарного файла", this->fileName);
        list.push_back(value);
    }
    in.close();
}

template <class T>
void FileBin<T>::save(const Queue<T>& list) const                       // сохранение записей через os.write
{
    std::ofstream out(this->fileName, std::ios::binary | std::ios::trunc);
    if (!out.is_open())
        throw FileException(FILE_OPEN, "Не удалось открыть бинарный файл для записи", this->fileName);

    for (QueueIterator<T> it = list.begin(); it != list.end(); ++it)
    {
        out.write(reinterpret_cast<const char*>(&*it), sizeof(T));
        if (!out)
            throw FileException(FILE_WRITE, "Ошибка записи бинарного файла", this->fileName);
    }
    out.close();
}

static void copyFixed(char* destination, int size, const char* source)  // копирование строки в фиксированный буфер
{
    strncpy_s(destination, size, source, _TRUNCATE);
}

template <class Record>
static void fillBaseRecord(Record& record, const Person* person)        // общие поля записи сотрудника и игрока
{
    record.person_id = person->getId();
    copyFixed(record.surname, STR_LEN, person->getSurname());
    copyFixed(record.name, STR_LEN, person->getName());
    record.age = person->getAge();
    record.salary = person->getSalary();
    copyFixed(record.contract_end, STR_LEN, person->getContractEnd());
}

static void terminateRecordStrings(StaffRecord& record)                 // страховка нулевых окончаний строк
{
    record.surname[STR_LEN - 1] = '\0';
    record.name[STR_LEN - 1] = '\0';
    record.contract_end[STR_LEN - 1] = '\0';
    record.title[STR_LEN - 1] = '\0';
}

static void terminateRecordStrings(PlayerRecord& record)
{
    record.surname[STR_LEN - 1] = '\0';
    record.name[STR_LEN - 1] = '\0';
    record.contract_end[STR_LEN - 1] = '\0';
    record.position[STR_LEN - 1] = '\0';
}

void FileTxt<Person*>::load(Queue<Person*>& list) const                 // загрузка текстовой таблицы через operator>>
{
    std::ifstream in(this->fileName);
    if (!in.is_open())
        throw FileException(FILE_OPEN, "Не удалось открыть текстовый файл", this->fileName);

    while (true)
    {
        int next = in.peek();
        if (next == std::char_traits<char>::eof())
            break;
        if (next == '\n' || next == '\r')
        {
            in.get();
            continue;
        }

        Person* value = nullptr;
        try
        {
            in >> value;
        }
        catch (const InputException& error)
        {
            throw FileException(FILE_FORMAT, error.what(), this->fileName);
        }

        if (!in)
        {
            if (in.eof())
                break;
            throw FileException(FILE_FORMAT, "Ошибка формата текстового файла", this->fileName);
        }
        list.push_back(value);
    }
    in.close();
}

void FileTxt<Person*>::save(const Queue<Person*>& list) const           // сохранение записей своего типа в таблицу
{
    std::ofstream out(this->fileName, std::ios::trunc);
    if (!out.is_open())
        throw FileException(FILE_OPEN, "Не удалось открыть текстовый файл для записи", this->fileName);

    for (QueueIterator<Person*> it = list.begin(); it != list.end(); ++it)
    {
        Person* person = *it;
        bool isStaff = (dynamic_cast<Staff*>(person) != nullptr);
        if ((this->kind == STAFF_RECORDS) != isStaff)
            continue;                                                   // только записи своего типа
        try
        {
            out << person << '\n';
        }
        catch (const InputException& error)
        {
            throw FileException(FILE_FORMAT, error.what(), this->fileName);
        }
        if (!out)
            throw FileException(FILE_WRITE, "Ошибка записи текстового файла", this->fileName);
    }
    out.close();
}

void FileBin<Person*>::load(Queue<Person*>& list) const                 // загрузка записей своего типа
{
    std::ifstream in(this->fileName, std::ios::binary);
    if (!in.is_open())
        throw FileException(FILE_OPEN, "Не удалось открыть бинарный файл", this->fileName);

    while (true)
    {
        int next = in.peek();
        if (next == std::char_traits<char>::eof())
            break;

        if (this->kind == STAFF_RECORDS)
        {
            StaffRecord record = {};
            in.read(reinterpret_cast<char*>(&record), sizeof(record));
            if (!in)
                throw FileException(FILE_READ, "Ошибка чтения бинарного файла", this->fileName);
            terminateRecordStrings(record);
            if (record.role != ROLE_MANAGEMENT && record.role != ROLE_COACH)
                throw FileException(FILE_FORMAT, "Недопустимая роль сотрудника", this->fileName);
            const char* role = (record.role == ROLE_MANAGEMENT) ? ROLE_MANAGEMENT_TEXT : ROLE_COACH_TEXT;
            list.push_back(new Staff(record.person_id, record.surname, record.name, record.age,
                record.salary, record.contract_end, role, record.title));
        }
        else
        {
            PlayerRecord record = {};
            in.read(reinterpret_cast<char*>(&record), sizeof(record));
            if (!in)
                throw FileException(FILE_READ, "Ошибка чтения бинарного файла", this->fileName);
            terminateRecordStrings(record);
            if (record.role == ROLE_GOALKEEPER)
                list.push_back(new Goalkeeper(record.person_id, record.surname, record.name, record.age,
                    record.salary, record.contract_end, record.number, record.matches_played,
                    record.is_injured, record.conceded_goals, record.saves));
            else if (record.role == ROLE_FIELD_PLAYER)
                list.push_back(new FieldPlayer(record.person_id, record.surname, record.name, record.age,
                    record.salary, record.contract_end, record.number, record.matches_played,
                    record.is_injured, record.position, record.goals, record.assists));
            else
                throw FileException(FILE_FORMAT, "Недопустимая роль игрока", this->fileName);
        }
    }
    in.close();
}

void FileBin<Person*>::save(const Queue<Person*>& list) const           // сохранение бинарных POD-записей своего типа
{
    std::ofstream out(this->fileName, std::ios::binary | std::ios::trunc);
    if (!out.is_open())
        throw FileException(FILE_OPEN, "Не удалось открыть бинарный файл для записи", this->fileName);

    for (QueueIterator<Person*> it = list.begin(); it != list.end(); ++it)
    {
        const Person* person = *it;
        if (this->kind == STAFF_RECORDS)
        {
            const Staff* staff = dynamic_cast<const Staff*>(person);
            if (staff == nullptr)
                continue;                                               // в staff.bin только сотрудников
            StaffRecord record = {};
            fillBaseRecord(record, staff);
            record.role = (strcmp(staff->getRole(), ROLE_MANAGEMENT_TEXT) == 0) ? ROLE_MANAGEMENT : ROLE_COACH;
            copyFixed(record.title, STR_LEN, staff->getTitle());
            out.write(reinterpret_cast<const char*>(&record), sizeof(record));
        }
        else
        {
            const Player* player = dynamic_cast<const Player*>(person);
            if (player == nullptr)
                continue;                                               // в players.bin только игроков
            PlayerRecord record = {};
            fillBaseRecord(record, player);
            record.number = player->getNumber();
            record.matches_played = player->getMatches();
            record.is_injured = player->getIsInjured();
            const FieldPlayer* fieldPlayer = dynamic_cast<const FieldPlayer*>(player);
            const Goalkeeper* goalkeeper = dynamic_cast<const Goalkeeper*>(player);
            if (fieldPlayer != nullptr)
            {
                record.role = ROLE_FIELD_PLAYER;
                record.goals = fieldPlayer->getGoals();
                record.assists = fieldPlayer->getAssists();
                copyFixed(record.position, STR_LEN, fieldPlayer->getPosition());
            }
            else if (goalkeeper != nullptr)
            {
                record.role = ROLE_GOALKEEPER;
                record.conceded_goals = goalkeeper->getConcededGoals();
                record.saves = goalkeeper->getSaves();
                copyFixed(record.position, STR_LEN, ROLE_GOALKEEPER_TEXT);
            }
            out.write(reinterpret_cast<const char*>(&record), sizeof(record));
        }
        if (!out)
            throw FileException(FILE_WRITE, "Ошибка записи бинарного файла", this->fileName);
    }
    out.close();
}

template class File<Person*>;

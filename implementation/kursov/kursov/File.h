#pragma once
#include <fstream>
#include <iostream>
#include <cstring>
#include "Queue.h"
#include "Exceptions.h"
#include "Constants.h"

enum RecordKind                                                          // тип записей, которые хранит файл
{
    STAFF_RECORDS,                                                       // сотрудники клуба
    PLAYER_RECORDS                                                       // игроки команды
};

template <class T>
class File                                                        // базовый интерфейс файла для очереди
{
protected:
    char fileName[FILE_PATH_LEN];                                       // путь к файлу данных

public:
    explicit File(const char* name);                                    // конструктор по имени файла
    virtual ~File();                                                    // виртуальный деструктор

    const char* getFileName() const noexcept;                           // получение имени файла
    virtual void load(Queue<T>& list) const = 0;                        // загрузка очереди из файла
    virtual void save(const Queue<T>& list) const = 0;                  // сохранение очереди в файл
};

template <class T>
class FileTxt : public File<T>                                          // текстовое файловое хранилище
{
public:
    explicit FileTxt(const char* name) : File<T>(name) {}

    void load(Queue<T>& list) const override;                           // загрузка записей через operator>>
    void save(const Queue<T>& list) const override;                     // сохранение записей через operator<<
};

template <class T>
class FileBin : public File<T>                                          // двоичное файловое хранилище
{
public:
    explicit FileBin(const char* name) : File<T>(name) {}

    void load(Queue<T>& list) const override;                           // загрузка POD-записей побайтово
    void save(const Queue<T>& list) const override;                     // сохранение POD-записей побайтово
};

class Person;
template <>
class FileTxt<Person*> : public File<Person*>                           // текстовая таблица полиморфного персонала
{
public:
    FileTxt(const char* name, RecordKind recordKind) : File<Person*>(name), kind(recordKind) {}

    void load(Queue<Person*>& list) const override;                     // загрузка записей через operator>>
    void save(const Queue<Person*>& list) const override;               // сохранение записей своего типа

private:
    RecordKind kind;                                                    // какие записи пишем в файл
};

template <>
class FileBin<Person*> : public File<Person*>                           // бинарные POD-записи полиморфного персонала
{
public:
    FileBin(const char* name, RecordKind recordKind) : File<Person*>(name), kind(recordKind) {}

    void load(Queue<Person*>& list) const override;                     // загрузка POD-записей своего типа
    void save(const Queue<Person*>& list) const override;               // сохранение POD-записей своего типа

private:
    RecordKind kind;                                                    // какой POD-формат использует файл
};

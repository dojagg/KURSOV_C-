#pragma once
#include <fstream>
#include <iostream>
#include <cstring>
#include "Queue.h"
#include "Exceptions.h"
#include "Constants.h"

class FileBase                                                          // общая часть файлового хранилища
{
protected:
    char fileName[FILE_PATH_LEN];                                       // путь к файлу данных

public:
    explicit FileBase(const char* name);                                // конструктор по имени файла
    virtual ~FileBase();                                                // виртуальный деструктор
    const char* getFileName() const noexcept;                           // получение имени файла
};

template <class T>
class File : public FileBase                                            // базовый интерфейс файла для очереди
{
public:
    explicit File(const char* name) : FileBase(name) {}
    virtual ~File() {}

    virtual void load(Queue<T>& list) const = 0;                        // загрузка очереди из файла
    virtual void save(const Queue<T>& list) const = 0;                  // сохранение очереди в файл
};

template <class T>
struct BinaryIO                                                         // двоичный обмен значениями типа T
{
    static void write(std::ostream& os, const T& value)                 // запись значения как последовательности байт
    {
        os.write(reinterpret_cast<const char*>(&value), sizeof(T));
    }

    static void read(std::istream& is, T& value)                        // чтение значения как последовательности байт
    {
        is.read(reinterpret_cast<char*>(&value), sizeof(T));
    }
};

class Person;
template <>
struct BinaryIO<Person*>                                                // специализация для полиморфного персонала
{
    static void write(std::ostream& os, Person* const& value);          // запись объекта Person
    static void read(std::istream& is, Person*& value);                 // чтение объекта Person
};

template <class T>
class FileTxt : public File<T>                                          // текстовое файловое хранилище
{
public:
    explicit FileTxt(const char* name) : File<T>(name) {}

    void load(Queue<T>& list) const override                            // загрузка записей через operator>>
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

    void save(const Queue<T>& list) const override                      // сохранение записей через operator<<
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
};

template <class T>
class FileBin : public File<T>                                          // двоичное файловое хранилище
{
public:
    explicit FileBin(const char* name) : File<T>(name) {}

    void load(Queue<T>& list) const override                            // загрузка записей через BinaryIO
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
            try
            {
                BinaryIO<T>::read(in, value);
            }
            catch (const InputException& error)
            {
                throw FileException(FILE_FORMAT, error.what(), this->fileName);
            }

            if (!in)
                throw FileException(FILE_READ, "Ошибка чтения бинарного файла", this->fileName);
            list.push_back(value);
        }
        in.close();
    }

    void save(const Queue<T>& list) const override                      // сохранение записей через BinaryIO
    {
        std::ofstream out(this->fileName, std::ios::binary | std::ios::trunc);
        if (!out.is_open())
            throw FileException(FILE_OPEN, "Не удалось открыть бинарный файл для записи", this->fileName);

        for (QueueIterator<T> it = list.begin(); it != list.end(); ++it)
        {
            try
            {
                BinaryIO<T>::write(out, *it);
            }
            catch (const InputException& error)
            {
                throw FileException(FILE_FORMAT, error.what(), this->fileName);
            }
            if (!out)
                throw FileException(FILE_WRITE, "Ошибка записи бинарного файла", this->fileName);
        }
        out.close();
    }
};

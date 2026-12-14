#pragma once
#include "Queue.h"
#include "Person.h"

template <class T>
class File                                                            // базовый интерфейс файлового хранилища
{
public:
    virtual ~File() {}                                                // виртуальный деструктор
    virtual void load(Queue<T>& list) const = 0;                      // загрузка очереди из файла
    virtual void save(const Queue<T>& list) const = 0;                // сохранение очереди в файл
};

template <class T>
class FileTxt : public File<T>                                      // текстовый файл для очереди
{
public:
    void load(Queue<T>& list) const override;                       // загрузка из стартовых текстовых файлов
    void save(const Queue<T>& list) const override;                 // сохранение в стартовые текстовые файлы
};

template <class T>
class FileBin : public File<T>                                      // бинарный файл для очереди
{
public:
    void load(Queue<T>& list) const override;                       // загрузка из бинарных файлов
    void save(const Queue<T>& list) const override;                 // сохранение в бинарные файлы
};

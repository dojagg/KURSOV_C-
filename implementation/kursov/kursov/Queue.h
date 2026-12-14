#pragma once
#include <iostream>
#include "Exceptions.h"

template <class T>
struct item
{
    T data;                                                             // Данные узла
    item<T>* prev;                                                      // Указатель на предыдущий узел
    item<T>* next;                                                      // Указатель на следующий узел

    item(T val);                                                        // Конструктор узла
};

template <class T>
struct QueueIterator
{
private:
    item<T>* current;                                                   // Текущий узел

public:
    QueueIterator(item<T>* node = nullptr);                             // Конструктор итератора
    T& operator*() const;                                               // Доступ к данным
    QueueIterator& operator++();                                        // Префиксный инкремент
    QueueIterator operator++(int);                                      // Постфиксный инкремент
    bool operator==(const QueueIterator& other) const;                  // Сравнение на равенство
    bool operator!=(const QueueIterator& other) const;                  // Сравнение на неравенство
    item<T>* getNode() const;                                           // Получение указателя на узел
};

template <class T>
struct Queue
{
private:
    item<T>* head;                                                      // Указатель на начало очереди
    item<T>* tail;                                                      // Указатель на конец очереди
    int count;                                                          // Количество элементов в очереди

public:
    Queue();                                                            // Конструктор по умолчанию
    ~Queue();                                                           // Деструктор

    Queue(const Queue&) = delete;                                       // Запрет копирования
    Queue& operator=(const Queue&) = delete;                            // Запрет присваивания

    void push_back(T node);                                             // Добавление в конец
    void push_front(T node);                                            // Добавление в начало
    bool remove(T node);                                                // Удаление узла
    item<T>* find(T node) const;                                        // Поиск узла
    void pop_back();                                                    // Удаление с конца
    void pop_front();                                                   // Удаление с начала
    void show() const;                                                  // Вывод элементов

    item<T>* detach(item<T>* node);                                     // Отсоединение узла
    void attachAt(int index, item<T>* node);                            // Вставка узла по индексу

    QueueIterator<T> begin() const;                                     // Итератор начала
    QueueIterator<T> end() const;                                       // Итератор конца

    int getCount() const;                                               // Получение счетчика
    item<T>* getBegin() const;                                          // Получение начала
    item<T>* getEnd() const;                                            // Получение конца
};

#pragma once
#include "Queue.h"
#include "Exceptions.h"

template <class T>
item<T>::item(T val)                                                    // Конструктор узла
{
    this->data = val;
    this->prev = nullptr;
    this->next = nullptr;
}

template <class T>
QueueIterator<T>::QueueIterator(item<T>* node)                          // Конструктор итератора
{
    this->current = node;
}

template <class T>
T& QueueIterator<T>::operator*() const                                  // Доступ к данным текущего узла
{
    return this->current->data;
}

template <class T>
QueueIterator<T>& QueueIterator<T>::operator++()                        // Префиксный инкремент
{
    if (this->current != nullptr)
        this->current = this->current->next;
    return *this;
}

template <class T>
QueueIterator<T> QueueIterator<T>::operator++(int)                      // Постфиксный инкремент
{
    QueueIterator<T> temp = *this;
    ++(*this);
    return temp;
}

template <class T>
bool QueueIterator<T>::operator==(const QueueIterator& other) const     // Сравнение на равенство
{
    return this->current == other.current;
}

template <class T>
bool QueueIterator<T>::operator!=(const QueueIterator& other) const     // Сравнение на неравенство
{
    return this->current != other.current;
}

template <class T>
item<T>* QueueIterator<T>::getNode() const                              // Получение указателя на узел
{
    return this->current;
}

template <class T>
Queue<T>::Queue()                                                       // Конструктор по умолчанию
{
    this->head = this->tail = nullptr;
    this->count = 0;
}

template <class T>
Queue<T>::~Queue()                                                      // Деструктор
{
    while (this->head != nullptr)
    {
        this->pop_front();
    }
}

template <class T>
void Queue<T>::push_back(T node)                                        // Добавление элемента в конец очереди
{
    item<T>* newNode = new item<T>(node);

    if (this->head == nullptr)
        this->head = this->tail = newNode;
    else
    {
        this->tail->next = newNode;
        newNode->prev = this->tail;
        this->tail = newNode;
    }
    this->count++;
}

template <class T>
void Queue<T>::push_front(T node)                                       // Добавление элемента в начало очереди
{
    item<T>* newNode = new item<T>(node);

    if (this->head == nullptr)
        this->head = this->tail = newNode;
    else
    {
        this->head->prev = newNode;
        newNode->next = this->head;
        this->head = newNode;
    }
    this->count++;
}

template <class T>
void Queue<T>::pop_front()                                              // Удаление элемента из начала очереди
{
    if (this->head == nullptr)
        throw ContainerException(CONTAINER_EMPTY_FRONT, "Попытка извлечения из пустой очереди");

    item<T>* temp = this->head->next;
    delete this->head;
    this->head = temp;

    if (this->head != nullptr)
        this->head->prev = nullptr;
    else
        this->tail = nullptr;

    this->count--;
}

template <class T>
void Queue<T>::pop_back()                                               // Удаление элемента из конца очереди
{
    if (this->tail == nullptr)
        throw ContainerException(CONTAINER_EMPTY_BACK, "Попытка извлечения из пустой очереди с конца");

    item<T>* temp = this->tail->prev;
    delete this->tail;
    this->tail = temp;

    if (this->tail != nullptr)
        this->tail->next = nullptr;
    else
        this->head = nullptr;

    this->count--;
}

template <class T>
item<T>* Queue<T>::find(T node) const                                   // Поиск узла
{
    item<T>* cur = this->head;
    while (cur != nullptr && cur->data != node)
        cur = cur->next;

    return cur;
}

template <class T>
bool Queue<T>::remove(T node)                                           // Удаление конкретного узла
{
    item<T>* cur = this->find(node);
    if (cur == nullptr)
        return false;

    if (cur == this->head)
        this->pop_front();
    else if (cur == this->tail)
        this->pop_back();
    else
    {
        item<T>* prev = cur->prev;
        item<T>* next = cur->next;
        delete cur;
        prev->next = next;
        next->prev = prev;
        this->count--;
    }

    return true;
}

template <class T>
item<T>* Queue<T>::detach(item<T>* node)                                // Отсоединение узла с проверкой принадлежности
{
    if (node == nullptr)
        return nullptr;

    item<T>* current = this->head;                                      // поиск узла в очереди
    while (current != nullptr && current != node)
        current = current->next;
    if (current == nullptr)
        throw ContainerException(CONTAINER_NODE_NOT_FOUND, "Узел не принадлежит очереди");

    if (node->prev != nullptr)
        node->prev->next = node->next;
    else
        this->head = node->next;

    if (node->next != nullptr)
        node->next->prev = node->prev;
    else
        this->tail = node->prev;

    node->prev = nullptr;
    node->next = nullptr;
    this->count--;
    return node;
}

template <class T>
void Queue<T>::attachAt(int index, item<T>* node)                       // Вставка узла на позицию
{
    if (node == nullptr)
        return;

    if (index < 0)
        index = 0;
    if (index > this->count)
        index = this->count;

    if (this->head == nullptr)
    {
        this->head = this->tail = node;
    }
    else if (index == 0)
    {
        node->next = this->head;
        this->head->prev = node;
        this->head = node;
    }
    else
    {
        item<T>* cur = this->head;
        for (int i = 0; i < index - 1 && cur->next != nullptr; i++)
            cur = cur->next;

        node->next = cur->next;
        node->prev = cur;
        if (cur->next != nullptr)
            cur->next->prev = node;
        else
            this->tail = node;
        cur->next = node;
    }
    this->count++;
}

template <class T>
void Queue<T>::show() const                                             // Вывод очереди
{
    item<T>* cur = this->head;
    while (cur != nullptr)
    {
        std::cout << cur->data << " ";
        cur = cur->next;
    }
}

template <class T>
QueueIterator<T> Queue<T>::begin() const
{
    return QueueIterator<T>(this->head);
}

template <class T>
QueueIterator<T> Queue<T>::end() const
{
    return QueueIterator<T>(nullptr);
}

template <class T>
int Queue<T>::getCount() const
{
    return this->count;
}

template <class T>
item<T>* Queue<T>::getBegin() const
{
    return this->head;
}

template <class T>
item<T>* Queue<T>::getEnd() const
{
    return this->tail;
}

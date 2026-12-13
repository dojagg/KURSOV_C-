#pragma once
#include <iostream>

template <class T>
struct item                                                             // узел динамической двунаправленной очереди
{
    T data;                                                             // хранимый объект или указатель
    item<T>* prev;                                                      // указатель на предыдущий узел
    item<T>* next;                                                      // указатель на следующий узел

    item(T val)
    {
        this->data = val;
        this->prev = nullptr;
        this->next = nullptr;
    }
};

template <class T>
struct Queue                                                            // шаблонная двунаправленная очередь
{
private:
    item<T>* begin;                                                     // указатель на начало очереди
    item<T>* end;                                                       // указатель на конец очереди
    int count;                                                          // текущее количество элементов в очереди

public:
    Queue()                                                             // конструктор пустой очереди
    {
        this->begin = nullptr;
        this->end = nullptr;
        this->count = 0;
    }

    ~Queue()                                                            // деструктор с очисткой памяти всех узлов
    {
        while (this->begin != nullptr)
        {
            this->pop_front();
        }
    }

    Queue(const Queue&) = delete;                                       // запрет копирования очереди
    Queue& operator=(const Queue&) = delete;                            // запрет присваивания очереди

    void push_back(T node)                                              // добавление элемента в конец очереди
    {
        item<T>* newNode = new item<T>(node);
        if (this->begin == nullptr)
        {
            this->begin = this->end = newNode;
        }
        else
        {
            this->end->next = newNode;
            newNode->prev = this->end;
            this->end = newNode;
        }
        this->count++;
    }

    void push_front(T node)                                             // добавление элемента в начало очереди
    {
        item<T>* newNode = new item<T>(node);
        if (this->begin == nullptr)
        {
            this->begin = this->end = newNode;
        }
        else
        {
            this->begin->prev = newNode;
            newNode->next = this->begin;
            this->begin = newNode;
        }
        this->count++;
    }

    void pop_front()                                                    // удаление элемента из начала очереди
    {
        if (this->begin != nullptr)
        {
            item<T>* temp = this->begin->next;
            delete this->begin;
            this->begin = temp;

            if (this->begin != nullptr)
                this->begin->prev = nullptr;
            else
                this->end = nullptr;

            this->count--;
        }
    }

    void pop_back()                                                     // удаление элемента из конца очереди
    {
        if (this->end != nullptr)
        {
            item<T>* temp = this->end->prev;
            delete this->end;
            this->end = temp;

            if (this->end != nullptr)
                this->end->next = nullptr;
            else
                this->begin = nullptr;

            this->count--;
        }
    }

    item<T>* find(T node) const                                         // поиск узла по значению данных
    {
        item<T>* cur = this->begin;
        while (cur != nullptr && cur->data != node)
            cur = cur->next;

        return cur;
    }

    bool remove(T node)                                                 // удаление конкретного узла из очереди
    {
        item<T>* cur = this->find(node);
        if (cur == nullptr)
            return false;

        if (cur == this->begin)
            this->pop_front();
        else if (cur == this->end)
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

    item<T>* detach(item<T>* node)                                      // отсоединение узла без удаления
    {
        if (node == nullptr)
            return nullptr;

        if (node->prev != nullptr)
            node->prev->next = node->next;
        else
            this->begin = node->next;

        if (node->next != nullptr)
            node->next->prev = node->prev;
        else
            this->end = node->prev;

        node->prev = nullptr;
        node->next = nullptr;
        this->count--;
        return node;
    }

    void attachAt(int index, item<T>* node)                             // возврат узла на заданную позицию
    {
        if (node == nullptr)
            return;

        if (index < 0)
            index = 0;
        if (index > this->count)
            index = this->count;

        if (this->begin == nullptr)
        {
            this->begin = this->end = node;
        }
        else if (index == 0)
        {
            node->next = this->begin;
            this->begin->prev = node;
            this->begin = node;
        }
        else
        {
            item<T>* cur = this->begin;
            for (int i = 0; i < index - 1 && cur->next != nullptr; i++)
                cur = cur->next;

            node->next = cur->next;
            node->prev = cur;
            if (cur->next != nullptr)
                cur->next->prev = node;
            else
                this->end = node;
            cur->next = node;
        }
        this->count++;
    }

    int getCount() const
    {
        return this->count;
    }

    item<T>* getBegin() const
    {
        return this->begin;
    }

    item<T>* getEnd() const
    {
        return this->end;
    }
};

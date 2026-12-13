#pragma once

template <class T>
struct stackItem                                                        // узел динамического стека
{
    T data;                                                             // хранимый объект или указатель
    stackItem<T>* next;                                                 // указатель на следующий узел

    stackItem(T val)
    {
        this->data = val;
        this->next = nullptr;
    }
};

template <class T>
struct Stack                                                            // шаблонный стек отмены операций
{
private:
    stackItem<T>* topNode;                                              // указатель на вершину стека
    int count;                                                          // текущее количество элементов

public:
    Stack()                                                             // конструктор пустого стека
    {
        this->topNode = nullptr;
        this->count = 0;
    }

    ~Stack()                                                            // освобождение всех узлов стека
    {
        while (!this->isEmpty())
        {
            this->pop();
        }
    }

    Stack(const Stack&) = delete;                                       // запрет копирования стека
    Stack& operator=(const Stack&) = delete;                            // запрет присваивания стека

    void push(T val)                                                    // добавление элемента на вершину
    {
        stackItem<T>* newNode = new stackItem<T>(val);
        newNode->next = this->topNode;
        this->topNode = newNode;
        this->count++;
    }

    void pop()                                                          // снятие верхнего элемента
    {
        if (this->topNode == nullptr)
            return;

        stackItem<T>* temp = this->topNode;
        this->topNode = this->topNode->next;
        delete temp;
        this->count--;
    }

    T top() const                                                       // чтение верхнего элемента
    {
        if (this->topNode == nullptr)
            return T();
        return this->topNode->data;
    }

    bool isEmpty() const
    {
        return this->topNode == nullptr;
    }

    int getCount() const
    {
        return this->count;
    }
};

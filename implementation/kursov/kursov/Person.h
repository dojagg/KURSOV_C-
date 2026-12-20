#pragma once
#include <iostream>
#include "Constants.h"

class Person                                                            // базовый класс человека
{
protected:
    int id;                                                             // уникальный идентификационный номер
    char surname[STR_LEN];                                              // фамилия
    char name[STR_LEN];                                                 // имя
    int age;                                                            // возраст
    double salary;                                                      // заработная плата
    char contractEnd[STR_LEN];                                          // дата окончания контракта

public:
    Person();                                                           // конструктор по умолчанию
    Person(int id, const char* surname, const char* name, int age, double salary, const char* contractEnd); // параметризованный конструктор
    Person(const Person& other);                                        // конструктор копирования
    virtual ~Person();                                                  // виртуальный деструктор для безопасного удаления

    int getId() const;                                                  // получение идентификатора
    const char* getSurname() const;                                     // получение фамилии
    const char* getName() const;                                        // получение имени
    int getAge() const;                                                 // получение возраста
    double getSalary() const;                                           // получение заработной платы
    const char* getContractEnd() const;                                 // получение даты окончания контракта

    void setSurname(const char* surname);                               // установка фамилии
    void setName(const char* name);                                     // установка имени
    void setAge(int age);                                               // установка возраста
    void setSalary(double salary);                                      // установка заработной платы
    void setContractEnd(const char* contractEnd);                       // установка даты окончания контракта

    virtual void printInfo() const;                                     // вывод на экран
    friend std::ostream& operator<<(std::ostream& os, const Person& person); // вывод объекта в поток
    friend std::istream& operator>>(std::istream& is, Person& person);  // ввод объекта из потока
};

std::ostream& operator<<(std::ostream& os, Person* const& person);      // сериализация указателя на персону
std::istream& operator>>(std::istream& is, Person*& person);            // чтение указателя на персону

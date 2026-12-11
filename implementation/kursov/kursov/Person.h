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
    Person();
    Person(int id, const char* surname, const char* name, int age, double salary, const char* contractEnd);
    virtual ~Person();                                                  // виртуальный деструктор для безопасного удаления

    int getId() const;
    const char* getSurname() const;
    const char* getName() const;
    int getAge() const;
    double getSalary() const;
    const char* getContractEnd() const;

    void setSurname(const char* surname);
    void setName(const char* name);
    void setAge(int age);
    void setSalary(double salary);
    void setContractEnd(const char* contractEnd);

    virtual Person* clone() const;                                      // создание копии объекта
    virtual void printInfo() const;                                     // вывод на экран
};

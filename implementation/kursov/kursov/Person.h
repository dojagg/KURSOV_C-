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

    virtual void printInfo() const;                                     // вывод на экран
};
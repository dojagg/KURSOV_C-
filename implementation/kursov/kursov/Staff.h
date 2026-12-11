#pragma once
#include "Person.h"

class Staff : public Person                                             // класс неигрового персонала
{
private:
    char role[STR_LEN];                                                 // категория (руководство или тренерский штаб)
    char title[STR_LEN];                                                // должность или категория лицензии

public:
    Staff();
    Staff(int id, const char* surname, const char* name, int age, double salary,
        const char* contractEnd, const char* role, const char* title);
    ~Staff() override;

    const char* getRole() const;
    const char* getTitle() const;

    void setRole(const char* role);
    void setTitle(const char* title);

    Person* clone() const override;                                     // создание копии сотрудника
    void printInfo() const override;                                    // переопределенный вывод данных сотрудника
};

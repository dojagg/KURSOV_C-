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
    Staff(const Staff& other);                                          // конструктор копирования
    ~Staff() override;

    const char* getRole() const;
    const char* getTitle() const;

    void setRole(const char* role);
    void setTitle(const char* title);

    void printInfo() const override;                                    // переопределенный вывод данных сотрудника
    static void printHeader();                                          // заголовок таблицы персонала
    friend std::ostream& operator<<(std::ostream& os, const Staff& staff); // вывод сотрудника в поток
    friend std::istream& operator>>(std::istream& is, Staff& staff);    // ввод сотрудника из потока
};

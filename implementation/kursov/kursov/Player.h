#pragma once
#include "Person.h"

class Player : public Person                                            // класс футболиста
{
protected:
    int number;                                                         // игровой номер на футболке
    int matches;                                                        // количество проведенных матчей
    bool isInjured;                                                     // статус готовности 

public:
    Player();
    Player(int id, const char* surname, const char* name, int age, double salary,
        const char* contractEnd, int number, int matches, bool isInjured);
    virtual ~Player() override;

    int getNumber() const;
    int getMatches() const;
    bool getIsInjured() const;
    void setIsInjured(bool status);                                     // изменение статуса здоровья игрока

    virtual double calculateRating() const = 0;                         // метод расчета рейтинга полезности
    void printInfo() const override;
};
#pragma once
#include "Player.h"

struct Goalkeeper : public Player                                        // класс вратаря команды
{
private:
    int concededGoals;                                                  // количество пропущенных мячей
    int saves;                                                          // количество отраженных ударов

public:
    Goalkeeper();
    Goalkeeper(int id, const char* surname, const char* name, int age, double salary,
        const char* contractEnd, int number, int matches, bool isInjured,
        int concededGoals, int saves);
    ~Goalkeeper() override;

    int getConcededGoals() const;
    int getSaves() const;

    void setConcededGoals(int concededGoals);
    void setSaves(int saves);

    Person* clone() const override;                                     // создание копии вратаря
    double calculateRating() const override;                            // расчет надежности
    void printInfo() const override;
};

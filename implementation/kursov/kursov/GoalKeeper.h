#pragma once
#include "Player.h"

class Goalkeeper : public Player                                       // класс вратаря команды
{
private:
    int concededGoals;                                                  // количество пропущенных мячей
    int saves;                                                          // количество отраженных ударов

public:
    Goalkeeper();
    Goalkeeper(int id, const char* surname, const char* name, int age, double salary,
        const char* contractEnd, int number, int matches, bool isInjured,
        int concededGoals, int saves);
    Goalkeeper(const Goalkeeper& other);                                // конструктор копирования
    ~Goalkeeper() override;

    int getConcededGoals() const;
    int getSaves() const;

    void setConcededGoals(int concededGoals);
    void setSaves(int saves);

    double calculateRating() const override;                            // расчет надежности
    void printInfo() const override;
    friend std::ostream& operator<<(std::ostream& os, const Goalkeeper& player); // вывод вратаря в поток
    friend std::istream& operator>>(std::istream& is, Goalkeeper& player); // ввод вратаря из потока
};

#pragma once
#include "Player.h"

class FieldPlayer : public Player                                       // класс полевого футболиста
{
private:
    char position[STR_LEN];                                             // амплуа: Защитник, Полузащитник или Нападающий
    int goals;                                                          // количество забитых голов
    int assists;                                                        // количество результативных передач

public:
    FieldPlayer();
    FieldPlayer(int id, const char* surname, const char* name, int age, double salary,
        const char* contractEnd, int number, int matches, bool isInjured,
        const char* position, int goals, int assists);
    FieldPlayer(const FieldPlayer& other);                              // конструктор копирования
    ~FieldPlayer() override;

    int getGoals() const;
    int getAssists() const;
    const char* getPosition() const;

    void setPosition(const char* position);
    void setGoals(int goals);
    void setAssists(int assists);

    double calculateRating() const override;                            // расчет полезности
    void printInfo() const override;
    friend std::ostream& operator<<(std::ostream& os, const FieldPlayer& player); // вывод полевого игрока в поток
    friend std::istream& operator>>(std::istream& is, FieldPlayer& player); // ввод полевого игрока из потока
};

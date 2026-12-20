#pragma once
#include "Constants.h"

typedef void (*TextValidator)(const char* value, const char* fieldName); // функция проверки строки

namespace validation                                                    // проверки данных предметной области
{
    void checkId(int id, const char* field);                            // проверка ID
    void checkAge(int age, const char* field);                          // проверка возраста
    void checkSalary(double salary, const char* field);                 // проверка оклада
    void checkRange(int value, int minVal, int maxVal, const char* field); // проверка диапазона
    void checkPersonText(const char* value, const char* field);         // ФИО и амплуа
    void checkTitleText(const char* value, const char* field);          // должность или лицензия
    void checkClubText(const char* value, const char* field);           // название клуба или стадиона
    void checkAddressText(const char* value, const char* field);        // адрес
    void checkRole(const char* role, const char* field);                // категория сотрудника
    void checkDate(const char* value, const char* field);               // дата в формате ДД.ММ.ГГГГ
    int parseInt(const char* text, int minVal, int maxVal, const char* field); // разбор целого числа
    double parseDouble(const char* text, bool mustBePositive, const char* field); // разбор дробного числа
}

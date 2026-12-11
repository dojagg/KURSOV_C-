#pragma once
#include "Constants.h"
#include "Queue.h"
#include "Person.h"

void clearInputStream();                                                // очистка потока ввода после ошибки
int readIntInRange(const char* prompt, int minVal, int maxVal);         // безопасный ввод целого числа в диапазоне
double readPositiveDouble(const char* prompt);                          // безопасный ввод положительного дробного числа
void readNonEmptyString(const char* prompt, char* buffer, int maxLen);  // безопасный ввод непустой строки

void initDefaultClub(ClubInfo& club);                                   // инициализация сведений о клубе
void showClubInfo(const ClubInfo& club);                                // вывод общей информации о клубе
bool isIdExists(const Queue<Person*>& list, int id);                    // проверка уникальности ID
bool isNumberUsed(const Queue<Person*>& list, int number);              // проверка занятости игрового номера
double calculateTotalPayroll(const Queue<Person*>& list);               // подсчет общего фонда зарплат

void fillClubList(Queue<Person*>& list, ClubInfo& club, int mode);      // начальное заполнение очереди
void showByCategory(const Queue<Person*>& list, int category);          // вывод списков с группировкой по категориям
void clearClubList(Queue<Person*>& list);                               // освобождение памяти объектов и очереди

void addRecord(Queue<Person*>& list, ClubInfo& club);                   // добавление новой записи в очередь
void editRecord(Queue<Person*>& list, const ClubInfo& club);            // редактирование записи по ID
void deleteRecord(Queue<Person*>& list, ClubInfo& club);                // удаление записи из очереди

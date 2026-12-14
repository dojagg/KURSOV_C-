#pragma once
#include "Person.h"
#include "Queue.h"
#include "Queue.cpp"
#include <vector>

class Player;

// POD-результат расчёта: только промежуточные показатели без инвариантов и методов
struct FinanceStats                                                    // сводная финансовая статистика клуба
{
    double total_salary;
    int staff_count;
    int players_count;
    std::vector<Person*> expiring_contracts;
};

void loadClubInfo(ClubInfo& club);                                      // чтение club_info.txt с автосозданием файла
void saveClubInfo(const ClubInfo& club);                                // сохранение реквизитов клуба в файл
void loadFromBinary(Queue<Person*>& list);                              // загрузка состава из staff.bin и players.bin
void loadFromInitText(Queue<Person*>& list);                            // загрузка состава из *_init.txt
void saveToBinary(const Queue<Person*>& list);                          // сохранение базы клуба в бинарные файлы
void saveToInitText(const Queue<Person*>& list);                        // сохранение базы клуба в стартовые текстовые файлы                          // сохранение базы клуба в бинарные файлы
void logAction(const char* action);                                     // запись события в системный журнал logs.txt
int getCurrentYear();                                                   // текущий год для проверки контрактов
bool isContractExpiringThisYear(const char* contractEnd);               // проверка окончания контракта в текущем году
FinanceStats collectFinanceStats(const Queue<Person*>& list);           // сбор финансовой статистики и контрактов
std::vector<Player*> buildMatchSquad(const Queue<Person*>& list);       // отбор и сортировка заявки на матч
void generateMatchSquad(const Queue<Person*>& list);                    // формирование заявки команды на матч
void generateFinanceReport(const Queue<Person*>& list, const ClubInfo& club); // формирование фин. отчета и контрактов
void registerPlayer(Queue<Person*>& list, ClubInfo& club, Player* newPlayer); // проверка и добавление нового игрока

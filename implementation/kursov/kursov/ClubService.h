#pragma once
#include "Person.h"
#include "Queue.h"
#include "Queue.cpp"
#include <vector>

class Player;


struct FinanceStats                                                    // сводная финансовая статистика клуба
{
    double total_salary;
    int staff_count;
    int players_count;
    std::vector<Person*> expiring_contracts;
};

void loadClubInfo(ClubInfo& club);                                      // чтение club_info.txt с автосозданием файла
void saveClubInfo(const ClubInfo& club);                                // сохранение реквизитов клуба в файл
void logAction(const char* action);                                     // запись события в системный журнал logs.txt
int getCurrentYear();                                                   // текущий год для проверки контрактов
bool isContractExpiringThisYear(const char* contractEnd);               // проверка окончания контракта в текущем году
FinanceStats collectFinanceStats(const Queue<Person*>& list);           // сбор финансовой статистики и контрактов
std::vector<Player*> buildMatchSquad(const Queue<Person*>& list);       // отбор и сортировка заявки на матч
const char* playerPosition(const Player* player);                       // амплуа игрока для заявки на матч
void generateMatchSquad(const Queue<Person*>& list);                    // формирование заявки команды на матч
void generateFinanceReport(const Queue<Person*>& list, const ClubInfo& club); // формирование фин. отчета и контрактов
void registerPlayer(Queue<Person*>& list, ClubInfo& club, Player* newPlayer, bool insertAtFront = false); // проверка и добавление игрока

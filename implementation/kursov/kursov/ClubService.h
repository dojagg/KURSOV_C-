#pragma once
#include "Queue.h"
#include "Person.h"

class Player;

void generateMatchSquad(const Queue<Person*>& list);                    // формирование заявки команды на матч
void saveToBinary(const Queue<Person*>& list);                          // сохранение базы клуба в бинарные файлы
void generateFinanceReport(const Queue<Person*>& list, const ClubInfo& club); // формирование фин. отчета и контрактов
void sortByCriterion(Queue<Person*>& list, int criterion);                // многокритериальная сортировка очереди
void registerPlayer(Queue<Person*>& list, ClubInfo& club, Player* newPlayer); // проверка и добавление нового игрока
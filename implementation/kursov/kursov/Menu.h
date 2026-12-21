#pragma once
#include "Constants.h"
#include "Person.h"
#include "Queue.h"
#include "Queue.cpp"
#include <stack>
#include "Input.h"

enum UndoType                                                           // тип выполняемой операции
{
    UNDO_ADD,                                                           // операция добавления
    UNDO_DELETE,                                                        // операция удаления
    UNDO_EDIT                                                           // операция редактирования
};

struct UndoAction                                                       // запись для стека возврата
{
    UndoType type;                                                      // тип сохраненного действия
    item<Person*>* queueNode;                                           // узел списка, затронутый в операции
    Person* prevSnapshot;                                               // снимок объекта до редактирования
    int position;                                                       // индекс позиции узла

    UndoAction()                                                        // конструктор по умолчанию
    {
        this->type = UNDO_EDIT;
        this->queueNode = nullptr;
        this->prevSnapshot = nullptr;
        this->position = 0;
    }

    UndoAction(UndoType actionType, item<Person*>* node, Person* snapshot, int pos) // параметризованный конструктор
    {
        this->type = actionType;
        this->queueNode = node;
        this->prevSnapshot = snapshot;
        this->position = pos;
    }
};


void showAppHeader();                                                   // вывод заголовка программы
void initDefaultClub(ClubInfo& club);                                   // инициализация сведений о клубе
void showClubInfo(const ClubInfo& club);                                // вывод общей информации о клубе
bool isIdExists(const Queue<Person*>& list, int id);                    // проверка уникальности ID
Person* findById(const Queue<Person*>& list, int id);                   // поиск записи по уникальному ID (MenuRecords.cpp)
void printRecord(const Person* target);                                 // печать одной записи с шапкой (MenuEdit.cpp)
bool isNumberUsed(const Queue<Person*>& list, int number);              // проверка занятости игрового номера
double calculateTotalPayroll(const Queue<Person*>& list);               // подсчет общего фонда зарплат

void fillClubList(Queue<Person*>& list, ClubInfo& club);                // начальное заполнение очереди
void showByCategory(const Queue<Person*>& list, int category);          // вывод списков с группировкой по категориям
void clearClubList(Queue<Person*>& list);                               // освобождение памяти объектов и очереди

void loadClubData(Queue<Person*>& list, ClubInfo& club);                // выбор источника и загрузка состава
void runMainMenu(Queue<Person*>& list, ClubInfo& club, std::stack<UndoAction>& undoStack); // главный цикл меню
void saveClubData(const Queue<Person*>& list, const ClubInfo& club);    // сохранение состава в выбранном формате

void addRecord(Queue<Person*>& list, ClubInfo& club, std::stack<UndoAction>& undoStack); // добавление новой записи в очередь
void editRecord(Queue<Person*>& list, const ClubInfo& club, std::stack<UndoAction>& undoStack); // редактирование записи по ID
void deleteRecord(Queue<Person*>& list, ClubInfo& club, std::stack<UndoAction>& undoStack); // удаление записи по критерию
void undoLastOperation(Queue<Person*>& list, ClubInfo& club, std::stack<UndoAction>& undoStack); // отмена последней операции
void clearUndoStack(std::stack<UndoAction>& undoStack);                 // очистка стека возврата при выходе

void searchRecords(const Queue<Person*>& list);                         // поиск записей по критериям сравнения
void sortRecords(Queue<Person*>& list, std::stack<UndoAction>& undoStack); // многокритериальная сортировка списка
void showFinanceSummary(const Queue<Person*>& list, const ClubInfo& club); // вывод финансовых показателей клуба
void showMatchSquad(const Queue<Person*>& list);                        // формирование заявки на матч

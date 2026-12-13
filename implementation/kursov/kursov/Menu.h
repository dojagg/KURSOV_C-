#pragma once
#include "Constants.h"
#include "Queue.h"
#include "Person.h"
#include "Stack.h"

enum UndoType                                                           // типы отменяемых операций
{
    UNDO_ADD,                                                           // отмена добавления
    UNDO_DELETE,                                                        // отмена удаления
    UNDO_EDIT                                                           // отмена редактирования
};

struct UndoAction                                                       // данные для отмены операции
{
    UndoType type;                                                      // тип выполненной операции
    item<Person*>* queueNode;                                           // узел очереди, связанный с операцией
    Person* prevSnapshot;                                               // снимок записи до редактирования
    int position;                                                       // позиция удалённого узла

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

void addRecord(Queue<Person*>& list, ClubInfo& club, Stack<UndoAction>& undoStack); // добавление новой записи в очередь
void editRecord(Queue<Person*>& list, const ClubInfo& club, Stack<UndoAction>& undoStack); // редактирование записи по ID
void deleteRecord(Queue<Person*>& list, ClubInfo& club, Stack<UndoAction>& undoStack); // удаление записи из очереди
void undoLastOperation(Queue<Person*>& list, ClubInfo& club, Stack<UndoAction>& undoStack); // отмена последней операции
void clearUndoStack(Stack<UndoAction>& undoStack);                      // очистка стека отмены при выходе

void searchRecords(const Queue<Person*>& list);                         // поиск записей по заданному параметру
void sortRecords(Queue<Person*>& list);                                 // сортировка очереди по выбранному критерию
void showFinanceSummary(const Queue<Person*>& list, const ClubInfo& club); // консольная финансовая сводка
void showMatchSquad(const Queue<Person*>& list);                        // консольная заявка на матч

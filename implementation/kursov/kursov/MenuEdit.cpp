#include "Menu.h"
#include "Staff.h"
#include "FieldPlayer.h"
#include "GoalKeeper.h"
#include "ClubService.h"
#include "Exceptions.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdio>

static bool isNumberUsedExcept(const Queue<Person*>& list, int number, const Person* except) // проверка номера без учета записи
{
    for (Person* person : list)
    {
        Player* pl = dynamic_cast<Player*>(person);
        if (pl != nullptr && pl != except && pl->getNumber() == number)
            return true;
    }
    return false;
}


static Person* copyPerson(const Person* target)                         // копия записи через конструкторы копирования
{
    if (target == nullptr)
        return nullptr;
    if (const Staff* staff = dynamic_cast<const Staff*>(target))
        return new Staff(*staff);
    if (const FieldPlayer* fieldPlayer = dynamic_cast<const FieldPlayer*>(target))
        return new FieldPlayer(*fieldPlayer);
    if (const Goalkeeper* goalkeeper = dynamic_cast<const Goalkeeper*>(target))
        return new Goalkeeper(*goalkeeper);
    return new Person(*target);
}


void printRecord(const Person* target)                           // печать одной записи с подходящей шапкой
{
    const Staff* st = dynamic_cast<const Staff*>(target);
    const FieldPlayer* fp = dynamic_cast<const FieldPlayer*>(target);
    const Goalkeeper* gk = dynamic_cast<const Goalkeeper*>(target);

    if (st != nullptr)
    {
        Staff::printHeader();
        st->printInfo();
    }
    else if (gk != nullptr)
    {
        Player::printHeader(true);
        gk->printInfo();
    }
    else if (fp != nullptr)
    {
        Player::printHeader(false);
        fp->printInfo();
    }
}


template <class Setter>
static void editTextField(const char* prompt, TextValidator validator, const char* fieldName, // правка текстового поля: ввод + сеттер + отчёт
    const Setter& setter, const char* success)
{
    char buffer[STR_LEN] = {};
    readValidatedString(prompt, buffer, STR_LEN, validator, fieldName);
    setter(buffer);
    std::cout << success << "\n";
}

template <class Setter>
static void editIntField(const char* label, int minVal, int maxVal, const Setter& setter, const char* success) // правка числового поля
{
    setter(readIntInRange(label, minVal, maxVal));
    std::cout << success << "\n";
}

static void editSalaryField(const Queue<Person*>& list, const ClubInfo& club, Person* target) // правка зарплаты с контролем бюджета
{
    double currentPayroll = calculateTotalPayroll(list);
    while (true)
    {
        double newSalary = readPositiveDouble("Введите новую заработную плату (BYN): ");
        if (currentPayroll - target->getSalary() + newSalary <= club.total_budget)
        {
            target->setSalary(newSalary);
            std::cout << "Зарплата успешно изменена!\n";
            break;
        }
        std::cout << "Ошибка: превышен бюджет клуба (" << club.total_budget
            << " BYN)! Текущий фонд без этой записи: "
            << currentPayroll - target->getSalary() << " BYN\n";
    }
}

static void editNumberField(const Queue<Person*>& list, const Person* target, Player* player) // правка номера с проверкой уникальности
{
    int newNumber = 0;
    while (true)
    {
        newNumber = readIntInRange("Введите новый игровой номер", MIN_NUMBER, MAX_NUMBER);
        if (!isNumberUsedExcept(list, newNumber, target))
            break;
        std::cout << "Ошибка: игровой номер " << newNumber
            << " уже занят другим футболистом!\n";
    }
    player->setNumber(newNumber);
    std::cout << "Игровой номер успешно изменен!\n";
}


void editRecord(Queue<Person*>& list, const ClubInfo& club, std::stack<UndoAction>& undoStack) // редактирование записи по ID
{
    if (list.getCount() == 0)
    {
        std::cout << "Очередь персонала пуста!\n";
        return;
    }

    int id = readIntInRange("Введите ID редактируемой записи", 1, MAX_ID);
    Person* target = findById(list, id);
    if (target == nullptr)
    {
        std::cout << "Запись с ID " << id << " не найдена!\n";
        return;
    }

    Staff* st = dynamic_cast<Staff*>(target);
    Player* pl = dynamic_cast<Player*>(target);
    FieldPlayer* fp = dynamic_cast<FieldPlayer*>(target);
    Goalkeeper* gk = dynamic_cast<Goalkeeper*>(target);

    std::cout << "\nТекущая запись:\n";
    printRecord(target);

    int maxChoice = 5;
    if (st != nullptr)
        maxChoice = 7;
    else if (fp != nullptr)
        maxChoice = 11;
    else if (gk != nullptr)
        maxChoice = 10;

    Person* prevSnapshot = copyPerson(target);                          // снимок состояния до правки
    bool changed = false;                                               // признак фактических изменений

    int choice = -1;
    try
    {
        do
        {
            std::cout << "\nДоступные для изменения поля:\n"
                << "1. Фамилия\n"
                << "2. Имя\n"
                << "3. Возраст\n"
                << "4. Зарплата\n"
                << "5. Дата контракта\n";
            if (st != nullptr)
            {
                std::cout << "6. Категория\n"
                    << "7. Должность / Лицензия\n";
            }
            else
            {
                std::cout << "6. Игровой номер\n"
                    << "7. Количество матчей\n"
                    << "8. Статус здоровья\n";
                if (fp != nullptr)
                    std::cout << "9. Амплуа\n"
                        << "10. Забитые голы\n"
                        << "11. Голевые передачи\n";
                else
                    std::cout << "9. Пропущенные мячи\n"
                        << "10. Отраженные удары (сейвы)\n";
            }
            std::cout << "0. Завершить редактирование\n";
    
            choice = readIntInRange("Выберите поле", 0, maxChoice);
            if (choice != 0)
                changed = true;
    
            switch (choice)                                             // правка поля: общие паттерны вынесены в editTextField/editIntField
            {
                case 1:
                    editTextField("Введите новую фамилию: ", validation::checkPersonText, "surname",
                        [&](const char* value) { target->setSurname(value); }, "Фамилия успешно изменена!");
                    break;
                case 2:
                    editTextField("Введите новое имя: ", validation::checkPersonText, "name",
                        [&](const char* value) { target->setName(value); }, "Имя успешно изменено!");
                    break;
                case 3:
                    editIntField("Введите новый возраст", MIN_AGE, MAX_AGE,
                        [&](int value) { target->setAge(value); }, "Возраст успешно изменен!");
                    break;
                case 4:
                    editSalaryField(list, club, target);                // зарплата: отдельный контроль бюджета
                    break;
                case 5:
                    editTextField("Введите новую дату контракта (ДД.ММ.ГГГГ): ", validation::checkDate, "contractEnd",
                        [&](const char* value) { target->setContractEnd(value); }, "Дата контракта успешно изменена!");
                    break;
                case 6:
                    if (st != nullptr)
                    {
                        int roleChoice = readIntInRange("Новая категория (1 - Руководство, 2 - Тренер)", 1, 2);
                        st->setRole(roleChoice == 1 ? ROLE_MANAGEMENT_TEXT : ROLE_COACH_TEXT);
                        std::cout << "Категория успешно изменена!\n";
                    }
                    else if (pl != nullptr)
                        editNumberField(list, target, pl);              // номер: отдельная проверка уникальности
                    break;
                case 7:
                    if (st != nullptr)
                        editTextField("Введите новую должность / лицензию: ", validation::checkTitleText, "title",
                            [&](const char* value) { st->setTitle(value); }, "Должность успешно изменена!");
                    else if (pl != nullptr)
                        editIntField("Введите новое количество матчей", 0, MAX_MATCHES,
                            [&](int value) { pl->setMatches(value); }, "Количество матчей успешно изменено!");
                    break;
                case 8:
                    if (pl != nullptr)
                    {
                        int injuredVal = readIntInRange("Новый статус (0 - здоров, 1 - травмирован)", 0, 1);
                        pl->setIsInjured(injuredVal == 1);
                        std::cout << "Статус здоровья успешно изменен!\n";
                    }
                    break;
                case 9:
                    if (fp != nullptr)
                        editTextField("Введите новое амплуа: ", validation::checkPersonText, "position",
                            [&](const char* value) { fp->setPosition(value); }, "Амплуа успешно изменено!");
                    else if (gk != nullptr)
                        editIntField("Введите новое количество пропущенных мячей", 0, MAX_CONCEDED,
                            [&](int value) { gk->setConcededGoals(value); }, "Пропущенные мячи успешно изменены!");
                    break;
                case 10:
                    if (fp != nullptr)
                        editIntField("Введите новое количество забитых мячей", 0, MAX_GOALS,
                            [&](int value) { fp->setGoals(value); }, "Забитые голы успешно изменены!");
                    else if (gk != nullptr)
                        editIntField("Введите новое количество сейвов", 0, MAX_SAVES,
                            [&](int value) { gk->setSaves(value); }, "Отраженные удары успешно изменены!");
                    break;
                case 11:
                    if (fp != nullptr)
                        editIntField("Введите новое количество передач", 0, MAX_ASSISTS,
                            [&](int value) { fp->setAssists(value); }, "Голевые передачи успешно изменены!");
                    break;
            }
    
        } while (choice != 0);
    }
    catch (...)
    {
        delete prevSnapshot;                                            // снимок не применён из-за ошибки ввода
        throw;
    }

    if (changed)
    {
        item<Person*>* editedNode = list.find(target);                  // узел с изменённой записью
        undoStack.push(UndoAction(UNDO_EDIT, editedNode, prevSnapshot, 0));
        logAction("Редактирование записи");                             // фиксация события в журнале
    }
    else
    {
        delete prevSnapshot;                                            // снимок не понадобился
    }

    std::cout << "Редактирование записи завершено.\n";
}


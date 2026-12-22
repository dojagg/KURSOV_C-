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

Person* findById(const Queue<Person*>& list, int id)            // поиск записи по ID
{
    for (Person* person : list)
    {
        if (person != nullptr && person->getId() == id)
            return person;
    }
    return nullptr;
}


static int findNodeIndex(const Queue<Person*>& list, item<Person*>* node) // позиция узла в очереди
{
    int index = 0;
    for (QueueIterator<Person*> it = list.begin(); it != list.end(); ++it)
    {
        if (it.getNode() == node)
            return index;
        index++;
    }
    return -1;
}


bool isIdExists(const Queue<Person*>& list, int id)                    // проверка наличия сотрудника с заданным ID
{
    return findById(list, id) != nullptr;
}

bool isNumberUsed(const Queue<Person*>& list, int number)              // проверка занятости номера среди футболистов
{
    for (Person* person : list)
    {
        if (person != nullptr)
        {
            Player* pl = dynamic_cast<Player*>(person);
            if (pl != nullptr && pl->getNumber() == number)
                return true;
        }
    }
    return false;
}

double calculateTotalPayroll(const Queue<Person*>& list)               // подсчет суммарного зарплатного фонда
{
    double sum = 0.0;
    for (Person* person : list)
    {
        if (person != nullptr)
            sum += person->getSalary();
    }
    return sum;
}


static Person* readNewPerson(const Queue<Person*>& list, const ClubInfo& club) // общий ввод новой персоны
{
    std::cout << "Выберите роль:\n"
        << "1. Руководство\n"
        << "2. Тренерский штаб\n"
        << "3. Полевой игрок\n"
        << "4. Вратарь\n";
    int roleChoice = readIntInRange("Ваш выбор", 1, 4);

    int id = 0;
    while (true)
    {
        id = readIntInRange("Введите уникальный ID", 1, MAX_ID);
        if (!isIdExists(list, id))
            break;
        std::cout << "Ошибка: персона с таким ID уже существует в очереди!\n";
    }

    char surname[STR_LEN] = {};
    char name[STR_LEN] = {};
    char contractEnd[STR_LEN] = {};
    readValidatedString("Введите фамилию: ", surname, STR_LEN, validation::checkPersonText, "surname");
    readValidatedString("Введите имя: ", name, STR_LEN, validation::checkPersonText, "name");
    int age = readIntInRange("Введите возраст", MIN_AGE, MAX_AGE);

    double salary = 0.0;
    double currentPayroll = calculateTotalPayroll(list);
    while (true)
    {
        salary = readPositiveDouble("Введите заработную плату (BYN): ");
        if (currentPayroll + salary <= club.total_budget)
            break;
        std::cout << "Ошибка: превышен общий бюджет клуба (" << club.total_budget
            << " BYN). Текущий зарплатный фонд: " << currentPayroll << " BYN!\n";
    }
    readValidatedString("Введите дату окончания контракта (ДД.ММ.ГГГГ): ", contractEnd, STR_LEN,
        validation::checkDate, "contractEnd");

    if (roleChoice == 1 || roleChoice == 2)
    {
        const char* roleStr = (roleChoice == 1) ? ROLE_MANAGEMENT_TEXT : ROLE_COACH_TEXT;
        char title[STR_LEN] = {};
        readValidatedString("Введите должность / категорию лицензии: ", title, STR_LEN,
            validation::checkTitleText, "title");
        return new Staff(id, surname, name, age, salary, contractEnd, roleStr, title);
    }

    int number = 0;
    while (true)
    {
        number = readIntInRange("Введите игровой номер", MIN_NUMBER, MAX_NUMBER);
        if (!isNumberUsed(list, number))
            break;
        std::cout << "Ошибка: игровой номер " << number << " уже занят другим футболистом!\n";
    }
    int matches = readIntInRange("Введите количество матчей", 0, MAX_MATCHES);
    int injuredVal = readIntInRange("Статус здоровья (0 - здоров, 1 - травмирован)", 0, 1);
    bool isInjured = (injuredVal == 1);

    if (roleChoice == 3)
    {
        char position[STR_LEN] = {};
        readValidatedString("Введите амплуа (Защитник/Полузащитник/Нападающий): ", position, STR_LEN,
            validation::checkPersonText, "position");
        int goals = readIntInRange("Введите забитые мячи", 0, MAX_GOALS);
        int assists = readIntInRange("Введите голевые передачи", 0, MAX_ASSISTS);
        return new FieldPlayer(id, surname, name, age, salary, contractEnd,
            number, matches, isInjured, position, goals, assists);
    }

    int conceded = readIntInRange("Введите пропущенные мячи", 0, MAX_CONCEDED);
    int saves = readIntInRange("Введите количество отраженных ударов", 0, MAX_SAVES);
    return new Goalkeeper(id, surname, name, age, salary, contractEnd,
        number, matches, isInjured, conceded, saves);
}


void fillClubList(Queue<Person*>& list, ClubInfo& club)                 // наполнение очереди данными
{
    int count = readIntInRange("Введите количество добавляемых персон", 1, MAX_INITIAL_INPUT);
    for (int i = 0; i < count; i++)
    {
        std::cout << "\n--- Ввод данных персоны #" << (i + 1) << " ---\n";
        try
        {
            Person* newPerson = readNewPerson(list, club);              // общий сценарий ввода
            list.push_back(newPerson);
            club.staff_count = list.getCount();
            std::cout << "Персона успешно добавлена в очередь!\n";
        }
        catch (const Exception& error)
        {
            std::cout << "Ошибка ввода записи: " << error.what() << "\n";
        }
    }
}


void addRecord(Queue<Person*>& list, ClubInfo& club, std::stack<UndoAction>& undoStack) // добавление новой записи в очередь
{
    if (list.getCount() >= MAX_RECORDS)
    {
        std::cout << "Ошибка: достигнуто максимальное количество записей ("
            << MAX_RECORDS << ")!\n";
        return;
    }

    std::cout << "\n--- Добавление новой записи ---\n";
    Person* newPerson = nullptr;
    try
    {
        newPerson = readNewPerson(list, club);                          // общий сценарий ввода
    }
    catch (const Exception& inputError)
    {
        std::cout << "Ошибка ввода записи: " << inputError.what() << "\n";
        return;
    }

    int insertMode = readIntInRange("Куда добавить запись (1 - в конец, 2 - в начало)", 1, 2);
    bool insertAtFront = (insertMode == 2);

    Player* newPlayer = dynamic_cast<Player*>(newPerson);
    if (newPlayer != nullptr)
    {
        try
        {
            registerPlayer(list, club, newPlayer, insertAtFront);       // регистрация через ClubService
        }
        catch (const Exception& registrationError)
        {
            delete newPlayer;                                           // объект не попал в очередь
            club.staff_count = list.getCount();
            std::cout << "Ошибка регистрации: " << registrationError.what() << "\n";
            return;
        }
    }
    else
    {
        if (insertAtFront)
            list.push_front(newPerson);                                 // вставка сотрудника в начало очереди
        else
            list.push_back(newPerson);                                  // вставка сотрудника в конец очереди
        club.staff_count = list.getCount();
    }

    item<Person*>* addedNode = list.find(newPerson);                    // узел для возможной отмены
    undoStack.push(UndoAction(UNDO_ADD, addedNode, nullptr, 0));

    std::cout << "Запись успешно добавлена "
        << (insertAtFront ? "в начало" : "в конец") << " очереди!\n";
    logAction("Добавление записи");                                     // фиксация события в журнале
}


void deleteRecord(Queue<Person*>& list, ClubInfo& club, std::stack<UndoAction>& undoStack) // удаление записи из очереди
{
    if (list.getCount() == 0)
    {
        std::cout << "Очередь персонала пуста!\n";
        return;
    }

    std::cout << "\nСпособ удаления:\n"
        << "1. По ID\n"
        << "2. Первая запись (начало очереди)\n"
        << "3. Последняя запись (конец очереди)\n"
        << "0. Отмена\n";
    int mode = readIntInRange("Ваш выбор", 0, 3);
    if (mode == 0)
        return;

    Person* target = nullptr;

    if (mode == 1)
    {
        int id = readIntInRange("Введите ID удаляемой записи", 1, MAX_ID);
        target = findById(list, id);
        if (target == nullptr)
        {
            std::cout << "Запись с ID " << id << " не найдена!\n";
            return;
        }
    }
    else if (mode == 2)
    {
        target = list.getBegin()->data;
    }
    else
    {
        target = list.getEnd()->data;
    }

    std::cout << "\nУдаляемая запись:\n";
    printRecord(target);

    int confirm = readIntInRange("Подтвердить удаление (1 - да, 0 - нет)", 0, 1);
    if (confirm == 0)
    {
        std::cout << "Удаление отменено.\n";
        return;
    }

    item<Person*>* deletedNode = list.find(target);                     // узел удаляемой записи
    int position = findNodeIndex(list, deletedNode);                    // позиция для восстановления
    list.detach(deletedNode);                                           // узел сохраняется для отмены
    undoStack.push(UndoAction(UNDO_DELETE, deletedNode, nullptr, position));

    club.staff_count = list.getCount();
    std::cout << "Запись успешно удалена из очереди!\n";
    logAction("Удаление записи");                                       // фиксация события в журнале
}


void undoLastOperation(Queue<Person*>& list, ClubInfo& club, std::stack<UndoAction>& undoStack) // отмена последней операции
{
    if (undoStack.empty())
    {
        setColor(COLOR_ERROR);                                           // красное сообщение: отмена невозможна
        std::cout << "Стек отмены пуст: нет операций для отмены!\n";
        setColor(COLOR_DEFAULT);
        return;
    }

    UndoAction action = undoStack.top();
    undoStack.pop();

    try
    {
        if (action.type == UNDO_ADD)
        {
            item<Person*>* node = list.detach(action.queueNode);        // извлечение добавленного узла
            if (node != nullptr)
            {
                delete node->data;
                delete node;
            }
            club.staff_count = list.getCount();
            setColor(COLOR_HEADER);                                     // бирюзовое подтверждение отмены
            std::cout << "Добавление записи отменено.\n";
            setColor(COLOR_DEFAULT);
        }
        else if (action.type == UNDO_DELETE)
        {
            list.attachAt(action.position, action.queueNode);           // возврат удалённой записи
            club.staff_count = list.getCount();
            setColor(COLOR_HEADER);
            std::cout << "Удаление записи отменено.\n";
            setColor(COLOR_DEFAULT);
        }
        else if (action.type == UNDO_EDIT)
        {
            if (action.queueNode != nullptr)
            {
                Person* edited = action.queueNode->data;
                action.queueNode->data = action.prevSnapshot;           // восстановление снимка
                delete edited;
            }
            setColor(COLOR_HEADER);
            std::cout << "Редактирование записи отменено.\n";
            setColor(COLOR_DEFAULT);
        }
    }
    catch (const Exception& error)                                      // узел мог быть перестроен сортировкой
    {
        setColor(COLOR_ERROR);                                          // красная ошибка отмены
        std::cout << "Отмена невозможна: " << error.what() << "\n";
        setColor(COLOR_DEFAULT);
    }

    logAction("Отмена последней операции");                             // фиксация отмены в журнале
}


void clearUndoStack(std::stack<UndoAction>& undoStack)                 // очистка стека отмены при выходе
{
    while (!undoStack.empty())
    {
        UndoAction action = undoStack.top();
        undoStack.pop();

        if (action.type == UNDO_DELETE)
        {
            delete action.queueNode->data;                              // удалённые записи не вернулись в очередь
            delete action.queueNode;
        }
        else if (action.type == UNDO_EDIT)
        {
            delete action.prevSnapshot;                                 // неиспользованный снимок
        }
    }
}


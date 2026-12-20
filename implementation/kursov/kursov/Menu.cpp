#include "Menu.h"
#include "Input.h"
#include "Algorithm.h"
#include "Staff.h"
#include "FieldPlayer.h"
#include "GoalKeeper.h"
#include "ClubService.h"
#include "Exceptions.h"
#include "File.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdio>
#include <vector>

void showAppHeader()                                                   // вывод заголовка программы
{
    std::cout << "\n=======================================================\n";
    std::cout << "  ИС «Сведения об игроках футбольной команды»\n";
    std::cout << "=======================================================\n";
}

static Person* findById(const Queue<Person*>& list, int id)            // поиск записи по уникальному ID
{
    for (Person* person : list)
    {
        if (person != nullptr && person->getId() == id)
            return person;
    }
    return nullptr;
}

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

void initDefaultClub(ClubInfo& club)                                   // базовая инициализация параметров футбольного клуба
{
    strncpy_s(club.club_name, STR_LEN, DEFAULT_CLUB_NAME, _TRUNCATE);
    club.foundation_year = DEFAULT_FOUNDATION_YEAR;
    strncpy_s(club.stadium, STR_LEN, DEFAULT_STADIUM, _TRUNCATE);
    strncpy_s(club.address, FULL_NAME_LEN, DEFAULT_ADDRESS, _TRUNCATE);
    club.staff_count = 0;
    club.total_budget = DEFAULT_TOTAL_BUDGET;
}

void showClubInfo(const ClubInfo& club)                                // печать карточки футбольного клуба
{
    std::cout << "\n========================================================================================\n";
    std::cout << "                      ФУТБОЛЬНЫЙ КЛУБ: " << club.club_name << "\n";
    std::cout << "========================================================================================\n";
    std::cout << " Год основания : " << club.foundation_year
        << " | Стадион: " << club.stadium << "\n";
    std::cout << " Адрес штаба   : " << club.address << "\n";
    std::cout << " Численность   : " << club.staff_count << " чел."
        << " | Годовой бюджет: " << std::fixed << std::setprecision(2)
        << club.total_budget << " BYN\n";
    std::cout << "========================================================================================\n\n";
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

static void printSeparator(int length)                                  // печать разделительной линии таблицы
{
    for (int i = 0; i < length; i++)
        std::cout << '-';
    std::cout << "\n";
}

static void printRecord(const Person* target)                           // печать одной записи с подходящей шапкой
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

void showByCategory(const Queue<Person*>& list, int category)          // печать списка с фильтрацией по категории
{
    if (list.getCount() == 0)
    {
        std::cout << "Очередь персонала пуста!\n";
        return;
    }

    // 1 - Все, 2 - Руководство, 3 - Тренеры, 4 - Полевые игроки, 5 - Вратари
    if (category == 1 || category == 2)
    {
        bool headerPrinted = false;
        for (Person* person : list)
        {
            Staff* st = dynamic_cast<Staff*>(person);
            if (st != nullptr && strcmp(st->getRole(), ROLE_MANAGEMENT_TEXT) == 0)
            {
                if (!headerPrinted)
                {
                    std::cout << "\n[РУКОВОДСТВО КЛУБА]\n";
                    Staff::printHeader();
                    headerPrinted = true;
                }
                st->printInfo();
            }
        }
    }

    if (category == 1 || category == 3)
    {
        bool headerPrinted = false;
        for (Person* person : list)
        {
            Staff* st = dynamic_cast<Staff*>(person);
            if (st != nullptr && strcmp(st->getRole(), ROLE_COACH_TEXT) == 0)
            {
                if (!headerPrinted)
                {
                    std::cout << "\n[ТРЕНЕРСКИЙ ШТАБ]\n";
                    Staff::printHeader();
                    headerPrinted = true;
                }
                st->printInfo();
            }
        }
    }

    if (category == 1 || category == 4)
    {
        bool headerPrinted = false;
        for (Person* person : list)
        {
            FieldPlayer* fp = dynamic_cast<FieldPlayer*>(person);
            if (fp != nullptr)
            {
                if (!headerPrinted)
                {
                    std::cout << "\n[ПОЛЕВЫЕ ИГРОКИ]\n";
                    Player::printHeader(false);
                    headerPrinted = true;
                }
                fp->printInfo();
            }
        }
    }

    if (category == 1 || category == 5)
    {
        bool headerPrinted = false;
        for (Person* person : list)
        {
            Goalkeeper* gk = dynamic_cast<Goalkeeper*>(person);
            if (gk != nullptr)
            {
                if (!headerPrinted)
                {
                    std::cout << "\n[ВРАТАРИ КОМАНДЫ]\n";
                    Player::printHeader(true);
                    headerPrinted = true;
                }
                gk->printInfo();
            }
        }
    }
    std::cout << "\nВсего записей в очереди: " << list.getCount() << "\n";
}

static Person* readNewPerson(const Queue<Person*>& list, const ClubInfo& club) // общий ввод новой персоны
{
    std::cout << "Выберите роль:\n"
        << "1. Руководство\n"
        << "2. Тренерский штаб\n"
        << "3. Полевой игрок\n"
        << "4. Вратарь\n";
    int roleChoice = readIntInRange("Ваш выбор: ", 1, 4);

    int id = 0;
    while (true)
    {
        id = readIntWithBounds("Введите уникальный ID", 1, MAX_ID);
        if (!isIdExists(list, id))
            break;
        std::cout << "Ошибка: персона с таким ID уже существует в очереди!\n";
    }

    char surname[STR_LEN] = {};
    char name[STR_LEN] = {};
    char contractEnd[STR_LEN] = {};
    readValidatedString("Введите фамилию: ", surname, STR_LEN, validation::checkPersonText, "surname");
    readValidatedString("Введите имя: ", name, STR_LEN, validation::checkPersonText, "name");
    int age = readIntWithBounds("Введите возраст", MIN_AGE, MAX_AGE);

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
        number = readIntWithBounds("Введите игровой номер", MIN_NUMBER, MAX_NUMBER);
        if (!isNumberUsed(list, number))
            break;
        std::cout << "Ошибка: игровой номер " << number << " уже занят другим футболистом!\n";
    }
    int matches = readIntWithBounds("Введите количество матчей", 0, MAX_MATCHES);
    int injuredVal = readIntInRange("Статус здоровья (0 - здоров, 1 - травмирован): ", 0, 1);
    bool isInjured = (injuredVal == 1);

    if (roleChoice == 3)
    {
        char position[STR_LEN] = {};
        readValidatedString("Введите амплуа (Защитник/Полузащитник/Нападающий): ", position, STR_LEN,
            validation::checkPersonText, "position");
        int goals = readIntWithBounds("Введите забитые мячи", 0, MAX_GOALS);
        int assists = readIntWithBounds("Введите голевые передачи", 0, MAX_ASSISTS);
        return new FieldPlayer(id, surname, name, age, salary, contractEnd,
            number, matches, isInjured, position, goals, assists);
    }

    int conceded = readIntWithBounds("Введите пропущенные мячи", 0, MAX_CONCEDED);
    int saves = readIntWithBounds("Введите количество отраженных ударов", 0, MAX_SAVES);
    return new Goalkeeper(id, surname, name, age, salary, contractEnd,
        number, matches, isInjured, conceded, saves);
}

void fillClubList(Queue<Person*>& list, ClubInfo& club)                 // наполнение очереди данными
{
    int count = readIntWithBounds("Введите количество добавляемых персон", 1, MAX_INITIAL_INPUT);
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

void clearClubList(Queue<Person*>& list)                               // освобождение памяти объектов и узлов очереди
{
    for (Person* person : list)
    {
        delete person;
    }
    while (list.getBegin() != nullptr)
        list.pop_front();                                               // удаление узлов без повторного удаления данных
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

    int insertMode = readIntInRange("Куда добавить запись (1 - в конец, 2 - в начало): ", 1, 2);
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

void editRecord(Queue<Person*>& list, const ClubInfo& club, std::stack<UndoAction>& undoStack) // редактирование записи по ID
{
    if (list.getCount() == 0)
    {
        std::cout << "Очередь персонала пуста!\n";
        return;
    }

    int id = readIntInRange("Введите ID редактируемой записи: ", 1, MAX_ID);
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

        choice = readIntInRange("Выберите поле: ", 0, maxChoice);
        if (choice != 0)
            changed = true;

        if (choice == 1)
        {
            char surname[STR_LEN] = {};
            readValidatedString("Введите новую фамилию: ", surname, STR_LEN,
                validation::checkPersonText, "surname");
            target->setSurname(surname);
            std::cout << "Фамилия успешно изменена!\n";
        }
        else if (choice == 2)
        {
            char name[STR_LEN] = {};
            readValidatedString("Введите новое имя: ", name, STR_LEN,
                validation::checkPersonText, "name");
            target->setName(name);
            std::cout << "Имя успешно изменено!\n";
        }
        else if (choice == 3)
        {
            int age = readIntWithBounds("Введите новый возраст", MIN_AGE, MAX_AGE);
            target->setAge(age);
            std::cout << "Возраст успешно изменен!\n";
        }
        else if (choice == 4)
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
        else if (choice == 5)
        {
            char contractEnd[STR_LEN] = {};
            readValidatedString("Введите новую дату контракта (ДД.ММ.ГГГГ): ", contractEnd, STR_LEN,
                validation::checkDate, "contractEnd");
            target->setContractEnd(contractEnd);
            std::cout << "Дата контракта успешно изменена!\n";
        }
        else if (choice == 6 && st != nullptr)
        {
            int roleChoice = readIntInRange("Новая категория (1 - Руководство, 2 - Тренер): ", 1, 2);
            st->setRole(roleChoice == 1 ? ROLE_MANAGEMENT_TEXT : ROLE_COACH_TEXT);
            std::cout << "Категория успешно изменена!\n";
        }
        else if (choice == 6 && pl != nullptr)
        {
            int newNumber = 0;
            while (true)
            {
                newNumber = readIntWithBounds("Введите новый игровой номер",
                    MIN_NUMBER, MAX_NUMBER);
                if (!isNumberUsedExcept(list, newNumber, target))
                    break;
                std::cout << "Ошибка: игровой номер " << newNumber
                    << " уже занят другим футболистом!\n";
            }
            pl->setNumber(newNumber);
            std::cout << "Игровой номер успешно изменен!\n";
        }
        else if (choice == 7 && st != nullptr)
        {
            char title[STR_LEN] = {};
            readValidatedString("Введите новую должность / лицензию: ", title, STR_LEN,
                validation::checkTitleText, "title");
            st->setTitle(title);
            std::cout << "Должность успешно изменена!\n";
        }
        else if (choice == 7 && pl != nullptr)
        {
            int matches = readIntWithBounds("Введите новое количество матчей", 0, MAX_MATCHES);
            pl->setMatches(matches);
            std::cout << "Количество матчей успешно изменено!\n";
        }
        else if (choice == 8 && pl != nullptr)
        {
            int injuredVal = readIntInRange("Новый статус (0 - здоров, 1 - травмирован): ", 0, 1);
            pl->setIsInjured(injuredVal == 1);
            std::cout << "Статус здоровья успешно изменен!\n";
        }
        else if (choice == 9 && fp != nullptr)
        {
            char position[STR_LEN] = {};
            readValidatedString("Введите новое амплуа: ", position, STR_LEN,
                validation::checkPersonText, "position");
            fp->setPosition(position);
            std::cout << "Амплуа успешно изменено!\n";
        }
        else if (choice == 9 && gk != nullptr)
        {
            int conceded = readIntWithBounds("Введите новое количество пропущенных мячей", 0, MAX_CONCEDED);
            gk->setConcededGoals(conceded);
            std::cout << "Пропущенные мячи успешно изменены!\n";
        }
        else if (choice == 10 && fp != nullptr)
        {
            int goals = readIntWithBounds("Введите новое количество забитых мячей", 0, MAX_GOALS);
            fp->setGoals(goals);
            std::cout << "Забитые голы успешно изменены!\n";
        }
        else if (choice == 10 && gk != nullptr)
        {
            int saves = readIntWithBounds("Введите новое количество сейвов", 0, MAX_SAVES);
            gk->setSaves(saves);
            std::cout << "Отраженные удары успешно изменены!\n";
        }
        else if (choice == 11 && fp != nullptr)
        {
            int assists = readIntWithBounds("Введите новое количество передач", 0, MAX_ASSISTS);
            fp->setAssists(assists);
            std::cout << "Голевые передачи успешно изменены!\n";
        }

    } while (choice != 0);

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
    int mode = readIntInRange("Ваш выбор: ", 0, 3);
    if (mode == 0)
        return;

    Person* target = nullptr;

    if (mode == 1)
    {
        int id = readIntInRange("Введите ID удаляемой записи: ", 1, MAX_ID);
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

    int confirm = readIntInRange("Подтвердить удаление (1 - да, 0 - нет): ", 0, 1);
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
        std::cout << "Стек отмены пуст: нет операций для отмены!\n";
        return;
    }

    UndoAction action = undoStack.top();
    undoStack.pop();

    if (action.type == UNDO_ADD)
    {
        item<Person*>* node = list.detach(action.queueNode);            // извлечение добавленного узла
        if (node != nullptr)
        {
            delete node->data;
            delete node;
        }
        club.staff_count = list.getCount();
        std::cout << "Добавление записи отменено.\n";
    }
    else if (action.type == UNDO_DELETE)
    {
        list.attachAt(action.position, action.queueNode);               // возврат удалённой записи
        club.staff_count = list.getCount();
        std::cout << "Удаление записи отменено.\n";
    }
    else if (action.type == UNDO_EDIT)
    {
        if (action.queueNode != nullptr)
        {
            Person* edited = action.queueNode->data;
            action.queueNode->data = action.prevSnapshot;               // восстановление снимка
            delete edited;
        }
        std::cout << "Редактирование записи отменено.\n";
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

struct SurnameQuery                                                     // предикат поиска по фамилии
{
    const char* text;
    bool operator()(const Person* person) const
    {
        return person != nullptr && strstr(person->getSurname(), text) != nullptr;
    }
};

struct RoleQuery                                                        // предикат поиска сотрудника по категории
{
    const char* role;
    bool operator()(const Staff* staff) const
    {
        return staff != nullptr && strcmp(staff->getRole(), role) == 0;
    }
};

struct PositionQuery                                                    // предикат поиска полевого игрока по амплуа
{
    const char* text;
    bool operator()(const FieldPlayer* player) const
    {
        return player != nullptr && strstr(player->getPosition(), text) != nullptr;
    }
};

struct GoalkeeperQuery                                                  // предикат отбора всех вратарей
{
    bool operator()(const Goalkeeper* player) const
    {
        return player != nullptr;
    }
};

template <class T, class Predicate>
static int searchAndPrint(const Queue<Person*>& list, const Predicate& predicate) // шаблонный поиск и вывод совпадений
{
    std::vector<T*> matches = Algorithm::findAll<Person, T>(list, predicate); // отбор через Algorithm
    for (std::size_t i = 0; i < matches.size(); i++)
        printRecord(matches[i]);                                        // вывод найденной записи
    return static_cast<int>(matches.size());
}

void searchRecords(const Queue<Person*>& list)                          // поиск записей по заданному параметру
{
    if (list.getCount() == 0)
    {
        std::cout << "Очередь персонала пуста!\n";
        return;
    }

    std::cout << "\nПараметры поиска:\n";
    std::cout << "1. По фамилии\n";
    std::cout << "2. По категории сотрудника\n";
    std::cout << "3. По амплуа полевого игрока\n";
    std::cout << "4. Все вратари команды\n";
    std::cout << "0. Отмена\n";
    int mode = readIntInRange("Ваш выбор: ", 0, 4);                     // выбор режима поиска

    if (mode == 0)
    {
        std::cout << "Поиск отменен.\n";
        return;
    }

    int foundCount = 0;                                                 // количество найденных записей

    if (mode == 1)                                                      // поиск по подстроке фамилии
    {
        char query[STR_LEN] = {};
        readNonEmptyString("Введите фамилию или её часть: ", query, STR_LEN);
        SurnameQuery surnameQuery = { query };
        foundCount = searchAndPrint<Person>(list, surnameQuery);        // шаблонный поиск по фамилии
    }
    else if (mode == 2)                                                 // поиск сотрудников по категории
    {
        int roleChoice = readIntInRange("Категория (1 - Руководство, 2 - Тренер): ", 1, 2);
        const char* role = (roleChoice == 1) ? ROLE_MANAGEMENT_TEXT : ROLE_COACH_TEXT; // текстовая метка категории
        RoleQuery roleQuery = { role };
        foundCount = searchAndPrint<Staff>(list, roleQuery);            // шаблонный поиск по категории
    }
    else if (mode == 3)                                                 // поиск полевых игроков по амплуа
    {
        char query[STR_LEN] = {};
        readNonEmptyString("Введите амплуа или его часть: ", query, STR_LEN);
        PositionQuery positionQuery = { query };
        foundCount = searchAndPrint<FieldPlayer>(list, positionQuery);  // шаблонный поиск по амплуа
    }
    else                                                                // вывод всех вратарей команды
    {
        GoalkeeperQuery goalkeeperQuery;
        foundCount = searchAndPrint<Goalkeeper>(list, goalkeeperQuery); // шаблонный отбор вратарей
    }

    if (foundCount == 0)
        std::cout << "Записи по заданному параметру не найдены!\n";
    else
        std::cout << "Найдено записей: " << foundCount << "\n";         // итог поиска

    char message[128] = {};
    sprintf_s(message, "Поиск записей: найдено %d", foundCount);
    logAction(message);                                                 // фиксация поиска в журнале
}

struct PersonCompare                                                    // компаратор для сортировки персон
{
    int criterion;                                                      // выбранный критерий сортировки

    bool operator()(Person* const& first, Person* const& second) const  // сравнение двух записей
    {
        if (criterion == 1)                                             // возраст по возрастанию
            return first->getAge() < second->getAge();

        if (criterion == 2)                                             // оклад по убыванию
            return first->getSalary() > second->getSalary();

        const Player* pl1 = dynamic_cast<const Player*>(first);         // рейтинг есть только у игроков
        const Player* pl2 = dynamic_cast<const Player*>(second);
        double rating1 = (pl1 != nullptr) ? pl1->calculateRating() : 0.0; // у сотрудников рейтинг нулевой
        double rating2 = (pl2 != nullptr) ? pl2->calculateRating() : 0.0;
        return rating1 > rating2;                                       // рейтинг по убыванию
    }
};

void sortRecords(Queue<Person*>& list)                                  // сортировка очереди по выбранному критерию
{
    if (list.getCount() < 2)
    {
        std::cout << "Недостаточно записей для сортировки!\n";
        return;
    }

    std::cout << "\nКритерии сортировки:\n";
    std::cout << "1. Возраст (по возрастанию)\n";
    std::cout << "2. Заработная плата (по убыванию)\n";
    std::cout << "3. Игровой рейтинг (по убыванию)\n";
    std::cout << "0. Отмена\n";
    int criterion = readIntInRange("Ваш выбор: ", 0, 3);                // выбор критерия

    if (criterion == 0)
    {
        std::cout << "Сортировка отменена.\n";
        return;
    }

    PersonCompare compare = { criterion };
    Algorithm::sortQueue<Person*>(list, compare);                      // сортировка через Algorithm и std::sort
    std::cout << "Сортировка выполнена успешно!\n";
    showByCategory(list, 1);                                            // показ отсортированного состава
}

void showFinanceSummary(const Queue<Person*>& list, const ClubInfo& club) // консольная финансовая сводка
{
    FinanceStats stats = collectFinanceStats(list);                     // единый расчет показателей

    std::cout << "\n========== ФИНАНСОВАЯ СВОДКА КЛУБА ==========\n";
    std::cout << "Клуб              : " << club.club_name << "\n";
    std::cout << "Годовой бюджет    : " << std::fixed << std::setprecision(2) << club.total_budget << " BYN\n";
    std::cout << "Фонд оплаты труда : " << stats.total_salary << " BYN\n";

    if (club.total_budget >= stats.total_salary)
        std::cout << "Состояние бюджета : профицит +" << club.total_budget - stats.total_salary << " BYN\n";
    else
        std::cout << "Состояние бюджета : дефицит " << club.total_budget - stats.total_salary << " BYN\n";

    std::cout << "Сотрудников       : " << stats.staff_count << "\n";
    std::cout << "Игроков           : " << stats.players_count << "\n";
    std::cout << "Контракты до " << getCurrentYear() << " : " << stats.expiring_contracts.size() << "\n";

    for (Person* person : stats.expiring_contracts)                     // список истекающих контрактов
    {
        std::cout << "  - " << person->getSurname() << " " << person->getName()
            << " (" << person->getContractEnd() << ")\n";
    }
    std::cout << "==============================================\n";
}

void showMatchSquad(const Queue<Person*>& list)                         // консольная заявка на матч
{
    std::vector<Player*> squad = Algorithm::buildMatchSquad(list);      // единый отбор и сортировка состава

    if (squad.empty())
    {
        std::cout << "В заявку не попал ни один здоровый игрок!\n";
        return;
    }

    int limit = static_cast<int>(squad.size());                         // состав уже ограничен лимитом
    std::cout << "\n========== ЗАЯВКА НА МАТЧ ==========\n";
    std::cout << std::left
        << std::setw(10) << "Статус"
        << std::setw(22) << "Фамилия"
        << std::setw(16) << "Имя"
        << std::setw(8) << "Номер"
        << "Рейтинг\n";
    printSeparator(63);

    for (int i = 0; i < limit; i++)
    {
        const char* status = (i < MAX_STARTING_LINEUP) ? "Основа" : "Запас"; // первые 11 игроков - основа
        std::cout << std::setw(10) << status
            << std::setw(22) << squad[i]->getSurname()
            << std::setw(16) << squad[i]->getName()
            << std::setw(8) << squad[i]->getNumber()
            << std::fixed << std::setprecision(2) << squad[i]->calculateRating() << "\n";
    }
    std::cout << "Всего в заявке: " << limit << " игроков.\n";
}

void loadClubData(Queue<Person*>& list, ClubInfo& club)                 // выбор источника и загрузка состава
{
    FileTxt<Person*> textFile(CLUB_INIT_FILE);                          // текстовый файл базы персон
    FileBin<Person*> binaryFile(CLUB_BIN_FILE);                         // бинарный файл базы персон
    std::cout << "\nВыберите источник начальных данных:\n";
    std::cout << "1. Ввести с клавиатуры\n";
    std::cout << "2. Загрузить из текстового файла\n";
    std::cout << "3. Загрузить из бинарного файла\n";
    int sourceChoice = readIntInRange("Ваш выбор: ", 1, 3);             // источник начальных данных

    bool isLoaded = false;
    if (sourceChoice == 2)
    {
        try
        {
            textFile.load(list);                                        // загрузка из club_init.txt
            isLoaded = true;
            std::cout << "Состав клуба загружен из текстового файла.\n";
            logAction("Загрузка состава из текстового файла");          // запись в журнал
        }
        catch (const Exception& textError)
        {
            clearClubList(list);                                        // очистка частичных данных
            std::cout << "Текстовый файл недоступен (" << textError.what() << ").\n";
        }
    }
    else if (sourceChoice == 3)
    {
        try
        {
            binaryFile.load(list);                                      // загрузка из club_data.bin
            isLoaded = true;
            std::cout << "Состав клуба загружен из бинарного файла.\n";
            logAction("Загрузка состава из бинарного файла");           // запись события в журнал
        }
        catch (const Exception& binaryError)
        {
            clearClubList(list);                                        // очистка частичных данных
            std::cout << "Бинарный файл недоступен (" << binaryError.what() << ").\n";
        }
    }

    if (!isLoaded)                                                      // ручной ввод при отсутствии данных
    {
        if (sourceChoice != 1)
            std::cout << "Требуется ручное заполнение начального состава.\n";
        fillClubList(list, club);
        logAction("Ручное заполнение состава");                         // запись события в журнал
    }
}

void runMainMenu(Queue<Person*>& list, ClubInfo& club, std::stack<UndoAction>& undoStack) // главный цикл меню
{
    int menuChoice = 0;
    do
    {
        std::cout << "\n---------------- ГЛАВНОЕ МЕНЮ ----------------\n";
        std::cout << "1. Просмотр списков персонала и игроков\n";
        std::cout << "2. Добавление новой записи\n";
        std::cout << "3. Редактирование записи по ID\n";
        std::cout << "4. Удаление записи\n";
        std::cout << "5. Отмена последней операции (Undo)\n";
        std::cout << "6. Поиск по параметрам\n";
        std::cout << "7. Многокритериальная сортировка\n";
        std::cout << "8. Финансовая сводка\n";
        std::cout << "9. Заявка на матч\n";
        std::cout << "10. Заявка на матч в файл (match_squad.txt)\n";
        std::cout << "11. Финансовый отчёт в файл (finance_report.txt)\n";
        std::cout << "0. Выход\n";
        menuChoice = readIntInRange("Выберите действие: ", 0, 11);

        if (menuChoice == 1)
        {
            std::cout << "\nВыберите категорию для просмотра:\n";
            std::cout << "1. Все сотрудники и игроки\n";
            std::cout << "2. Руководство клуба\n";
            std::cout << "3. Тренерский штаб\n";
            std::cout << "4. Полевые игроки\n";
            std::cout << "5. Вратари команды\n";
            int catChoice = readIntInRange("Ваш выбор: ", 1, 5);
            showByCategory(list, catChoice);
        }
        else if (menuChoice == 2)
        {
            addRecord(list, club, undoStack);
        }
        else if (menuChoice == 3)
        {
            try
            {
                editRecord(list, club, undoStack);
            }
            catch (const Exception& editError)
            {
                std::cout << "Ошибка редактирования: " << editError.what() << "\n";
            }
        }
        else if (menuChoice == 4)
        {
            deleteRecord(list, club, undoStack);
        }
        else if (menuChoice == 5)
        {
            undoLastOperation(list, club, undoStack);
        }
        else if (menuChoice == 6)
        {
            searchRecords(list);                                        // поиск по параметрам
        }
        else if (menuChoice == 7)
        {
            sortRecords(list);                                          // сортировка состава
        }
        else if (menuChoice == 8)
        {
            showFinanceSummary(list, club);                             // финансовая сводка
        }
        else if (menuChoice == 9)
        {
            showMatchSquad(list);                                       // заявка на матч
        }
        else if (menuChoice == 10)
        {
            try
            {
                generateMatchSquad(list);                               // файл match_squad.txt
                std::cout << "Заявка сохранена в match_squad.txt.\n";
                logAction("Формирование заявки в файл match_squad.txt");
            }
            catch (const Exception& reportError)
            {
                std::cout << "Ошибка формирования заявки: " << reportError.what() << "\n";
            }
        }
        else if (menuChoice == 11)
        {
            try
            {
                generateFinanceReport(list, club);                      // файл finance_report.txt
                std::cout << "Отчёт сохранён в finance_report.txt.\n";
                logAction("Формирование финансового отчёта в файл finance_report.txt");
            }
            catch (const Exception& reportError)
            {
                std::cout << "Ошибка формирования отчёта: " << reportError.what() << "\n";
            }
        }

    } while (menuChoice != 0);
}

void saveClubData(const Queue<Person*>& list, const ClubInfo& club)   // сохранение состава в выбранном формате
{
    FileTxt<Person*> textFile(CLUB_INIT_FILE);                          // текстовый файл базы персон
    FileBin<Person*> binaryFile(CLUB_BIN_FILE);                         // бинарный файл базы персон

    std::cout << "\nСохранить данные перед выходом?\n";
    std::cout << "1. В текстовый файл\n";
    std::cout << "2. В бинарный файл\n";
    std::cout << "3. В оба формата\n";
    std::cout << "0. Не сохранять\n";
    int saveChoice = readIntInRange("Ваш выбор: ", 0, 3);               // формат сохранения данных

    try
    {
        if (saveChoice == 1 || saveChoice == 3)
        {
            textFile.save(list);                                        // сохранение в club_init.txt
            std::cout << "Данные сохранены в текстовый файл.\n";
            logAction("Сохранение базы клуба в текстовый файл");
        }
        if (saveChoice == 2 || saveChoice == 3)
        {
            binaryFile.save(list);                                      // сохранение в club_data.bin
            std::cout << "Данные сохранены в бинарный файл.\n";
            logAction("Сохранение базы клуба в бинарный файл");
        }
        if (saveChoice != 0)
        {
            saveClubInfo(club);                                         // сохранение реквизитов
            logAction("Сохранение реквизитов клуба");                   // запись события в журнал
        }
    }
    catch (const Exception& saveError)
    {
        std::cout << "Ошибка сохранения данных: " << saveError.what() << "\n";
    }
}

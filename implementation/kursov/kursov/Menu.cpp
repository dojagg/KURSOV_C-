#include "Menu.h"
#include "Staff.h"
#include "FieldPlayer.h"
#include "GoalKeeper.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <limits>

static Person* findById(const Queue<Person*>& list, int id)            // поиск записи по уникальному ID
{
    item<Person*>* cur = list.getBegin();
    while (cur != nullptr)
    {
        if (cur->data != nullptr && cur->data->getId() == id)
            return cur->data;
        cur = cur->next;
    }
    return nullptr;
}

static bool isNumberUsedExcept(const Queue<Person*>& list, int number, const Person* except) // проверка номера без учета записи
{
    item<Person*>* cur = list.getBegin();
    while (cur != nullptr)
    {
        Player* pl = dynamic_cast<Player*>(cur->data);
        if (pl != nullptr && pl != except && pl->getNumber() == number)
            return true;
        cur = cur->next;
    }
    return false;
}

static int findNodeIndex(const Queue<Person*>& list, item<Person*>* node) // позиция узла в очереди
{
    int index = 0;
    item<Person*>* cur = list.getBegin();
    while (cur != nullptr)
    {
        if (cur == node)
            return index;
        cur = cur->next;
        index++;
    }
    return -1;
}

void clearInputStream()                                                 // очистка потока ввода от некорректных символов
{
    std::cin.clear();
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}

int readIntInRange(const char* prompt, int minVal, int maxVal)         // надежное считывание целого числа в заданном диапазоне
{
    int val = 0;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> val)
        {
            if (val >= minVal && val <= maxVal)
            {
                clearInputStream();
                return val;
            }
            std::cout << "Ошибка: значение должно быть в диапазоне от "
                << minVal << " до " << maxVal << "!\n";
        }
        else
        {
            if (std::cin.eof())
                return minVal;
            std::cout << "Ошибка: некорректный ввод, требуется целое число!\n";
        }
        clearInputStream();
    }
}

double readPositiveDouble(const char* prompt)                          // считывание строго положительного дробного числа
{
    double val = 0.0;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> val)
        {
            if (val > 0.0)
            {
                clearInputStream();
                return val;
            }
            std::cout << "Ошибка: число должно быть строго больше нуля!\n";
        }
        else
        {
            if (std::cin.eof())
                return 0.0;
            std::cout << "Ошибка: некорректный ввод, требуется число!\n";
        }
        clearInputStream();
    }
}

void readNonEmptyString(const char* prompt, char* buffer, int maxLen)  // считывание непустой строки заданной длины
{
    while (true)
    {
        std::cout << prompt;
        if (std::cin.getline(buffer, maxLen))
        {
            size_t len = strlen(buffer);
            bool hasNonSpace = false;
            for (size_t i = 0; i < len; i++)
            {
                if (buffer[i] != ' ' && buffer[i] != '\t')
                {
                    hasNonSpace = true;
                    break;
                }
            }
            if (hasNonSpace)
                return;
            std::cout << "Ошибка: строка не может быть пустой!\n";
        }
        else
        {
            if (std::cin.eof())
                return;
            clearInputStream();
            std::cout << "Ошибка: превышена максимальная длина строки!\n";
        }
    }
}

void initDefaultClub(ClubInfo& club)                                   // базовая инициализация параметров футбольного клуба
{
    strncpy_s(club.club_name, STR_LEN, "Динамо-Минск", _TRUNCATE);
    club.foundation_year = 1927;
    strncpy_s(club.stadium, STR_LEN, "Динамо", _TRUNCATE);
    strncpy_s(club.address, FULL_NAME_LEN, "г. Минск, ул. Кирова 8", _TRUNCATE);
    club.staff_count = 0;
    club.total_budget = 5500000.00;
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
    item<Person*>* cur = list.getBegin();
    while (cur != nullptr)
    {
        if (cur->data != nullptr)
        {
            Player* pl = dynamic_cast<Player*>(cur->data);
            if (pl != nullptr && pl->getNumber() == number)
                return true;
        }
        cur = cur->next;
    }
    return false;
}

double calculateTotalPayroll(const Queue<Person*>& list)               // подсчет суммарного зарплатного фонда
{
    double sum = 0.0;
    item<Person*>* cur = list.getBegin();
    while (cur != nullptr)
    {
        if (cur->data != nullptr)
            sum += cur->data->getSalary();
        cur = cur->next;
    }
    return sum;
}

static const int STAFF_ROW_WIDTH = 99;                                  // ширина строки таблицы сотрудников
static const int PLAYER_ROW_WIDTH = 126;                                // ширина строки таблицы игроков

static void printSeparator(int length)                                  // печать разделительной линии таблицы
{
    for (int i = 0; i < length; i++)
        std::cout << '-';
    std::cout << "\n";
}

static void printStaffHeader()                                          // заголовок таблицы персонала клуба
{
    std::cout << std::left
        << std::setw(5) << "ID"
        << std::setw(14) << "Фамилия"
        << std::setw(12) << "Имя"
        << std::setw(8) << "Возраст"
        << std::setw(12) << "Оклад (BYN)"
        << std::setw(12) << "Контракт до"
        << std::setw(12) << "Категория"
        << "Должность / Лицензия"
        << "\n";
    printSeparator(STAFF_ROW_WIDTH);
}

static void printPlayerHeader(bool isGoalkeeper)                        // заголовок таблицы игроков клуба
{
    std::cout << std::left
        << std::setw(5) << "ID"
        << std::setw(14) << "Фамилия"
        << std::setw(12) << "Имя"
        << std::setw(8) << "Возраст"
        << std::setw(12) << "Оклад (BYN)"
        << std::setw(12) << "Контракт до"
        << std::setw(6) << "Номер"
        << std::setw(6) << "Матчи"
        << std::setw(12) << "Статус"
        << std::setw(13) << "Амплуа"
        << std::setw(10) << (isGoalkeeper ? "Пропущено" : "Голы")
        << std::setw(7) << (isGoalkeeper ? "Сейвы" : "Пасы")
        << "Рейтинг"
        << "\n";
    printSeparator(PLAYER_ROW_WIDTH);
}

static void printRecord(const Person* target)                           // печать одной записи с подходящей шапкой
{
    const Staff* st = dynamic_cast<const Staff*>(target);
    const FieldPlayer* fp = dynamic_cast<const FieldPlayer*>(target);
    const Goalkeeper* gk = dynamic_cast<const Goalkeeper*>(target);

    if (st != nullptr)
    {
        printStaffHeader();
        st->printInfo();
    }
    else if (gk != nullptr)
    {
        printPlayerHeader(true);
        gk->printInfo();
    }
    else if (fp != nullptr)
    {
        printPlayerHeader(false);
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
        item<Person*>* cur = list.getBegin();
        while (cur != nullptr)
        {
            Staff* st = dynamic_cast<Staff*>(cur->data);
            if (st != nullptr && strcmp(st->getRole(), "Руководство") == 0)
            {
                if (!headerPrinted)
                {
                    std::cout << "\n[РУКОВОДСТВО КЛУБА]\n";
                    printStaffHeader();
                    headerPrinted = true;
                }
                st->printInfo();
            }
            cur = cur->next;
        }
    }

    if (category == 1 || category == 3)
    {
        bool headerPrinted = false;
        item<Person*>* cur = list.getBegin();
        while (cur != nullptr)
        {
            Staff* st = dynamic_cast<Staff*>(cur->data);
            if (st != nullptr && strcmp(st->getRole(), "Тренер") == 0)
            {
                if (!headerPrinted)
                {
                    std::cout << "\n[ТРЕНЕРСКИЙ ШТАБ]\n";
                    printStaffHeader();
                    headerPrinted = true;
                }
                st->printInfo();
            }
            cur = cur->next;
        }
    }

    if (category == 1 || category == 4)
    {
        bool headerPrinted = false;
        item<Person*>* cur = list.getBegin();
        while (cur != nullptr)
        {
            FieldPlayer* fp = dynamic_cast<FieldPlayer*>(cur->data);
            if (fp != nullptr)
            {
                if (!headerPrinted)
                {
                    std::cout << "\n[ПОЛЕВЫЕ ИГРОКИ]\n";
                    printPlayerHeader(false);
                    headerPrinted = true;
                }
                fp->printInfo();
            }
            cur = cur->next;
        }
    }

    if (category == 1 || category == 5)
    {
        bool headerPrinted = false;
        item<Person*>* cur = list.getBegin();
        while (cur != nullptr)
        {
            Goalkeeper* gk = dynamic_cast<Goalkeeper*>(cur->data);
            if (gk != nullptr)
            {
                if (!headerPrinted)
                {
                    std::cout << "\n[ВРАТАРИ КОМАНДЫ]\n";
                    printPlayerHeader(true);
                    headerPrinted = true;
                }
                gk->printInfo();
            }
            cur = cur->next;
        }
    }
    std::cout << "\nВсего записей в очереди: " << list.getCount() << "\n";
}

void fillClubList(Queue<Person*>& list, ClubInfo& club, int mode)      // наполнение очереди данными
{
    if (mode == 2)                                                      // автозаполнение по табл. 2.3 и 2.4 отчета
    {
        list.push_back(new Staff(101, "Толмач", "Андрей", 46, 8500.00,
            "31.12.2026", "Руководство", "Генеральный директор"));
        list.push_back(new Staff(102, "Скрипченко", "Вадим", 50, 14000.00,
            "31.12.2026", "Тренер", "Главный тренер (PRO)"));
        list.push_back(new Staff(103, "Павлюкович", "Сергей", 52, 7200.00,
            "31.12.2027", "Тренер", "Старший тренер (A)"));
        list.push_back(new Staff(104, "Дрозд", "Андрей", 44, 6000.00,
            "30.06.2026", "Тренер", "Тренер вратарей (B)"));

        list.push_back(new Goalkeeper(201, "Лапоухов", "Федор", 23, 9500.00,
            "31.12.2026", 13, 28, false, 18, 110));
        list.push_back(new FieldPlayer(202, "Политевич", "Сергей", 36, 12000.00,
            "30.06.2026", 6, 26, false, "Защитник", 3, 2));
        list.push_back(new FieldPlayer(203, "Адеми", "Раймонд", 26, 11500.00,
            "31.12.2027", 11, 27, false, "Нападающий", 14, 5));
        list.push_back(new Goalkeeper(204, "Шпаковский", "Денис", 24, 5500.00,
            "31.12.2026", 1, 6, false, 5, 20));

        club.staff_count = list.getCount();
        std::cout << "Успешно загружено " << club.staff_count << " демонстрационных записей клуба.\n";
    }
    else                                                                // пошаговый ручной ввод
    {
        int count = readIntInRange("Введите количество добавляемых персон (1 - 50): ", 1, 50);
        for (int i = 0; i < count; i++)
        {
            std::cout << "\n--- Ввод данных персоны #" << (i + 1) << " ---\n";
            std::cout << "Выберите роль:\n"
                << "1. Руководство\n"
                << "2. Тренерский штаб\n"
                << "3. Полевой игрок\n"
                << "4. Вратарь\n";
            int roleChoice = readIntInRange("Ваш выбор: ", 1, 4);

            int id = 0;
            while (true)
            {
                id = readIntInRange("Введите уникальный ID (1 - 9999): ", 1, 9999);
                if (!isIdExists(list, id))
                    break;
                std::cout << "Ошибка: персона с таким ID уже существует в очереди!\n";
            }

            char surname[STR_LEN] = {};
            char name[STR_LEN] = {};
            char contractEnd[STR_LEN] = {};
            readNonEmptyString("Введите фамилию: ", surname, STR_LEN);
            readNonEmptyString("Введите имя: ", name, STR_LEN);
            int age = readIntInRange("Введите возраст (16 - 75): ", MIN_AGE, MAX_AGE);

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
            readNonEmptyString("Введите дату окончания контракта (ДД.ММ.ГГГГ): ", contractEnd, STR_LEN);

            if (roleChoice == 1 || roleChoice == 2)
            {
                const char* roleStr = (roleChoice == 1) ? "Руководство" : "Тренер";
                char title[STR_LEN] = {};
                readNonEmptyString("Введите должность / категорию лицензии: ", title, STR_LEN);
                list.push_back(new Staff(id, surname, name, age, salary, contractEnd, roleStr, title));
            }
            else
            {
                int number = 0;
                while (true)
                {
                    number = readIntInRange("Введите игровой номер (1 - 99): ", MIN_NUMBER, MAX_NUMBER);
                    if (!isNumberUsed(list, number))
                        break;
                    std::cout << "Ошибка: игровой номер " << number << " уже занят другим футболистом!\n";
                }
                int matches = readIntInRange("Введите количество матчей (0 - 2000): ", 0, 2000);
                int injuredVal = readIntInRange("Статус здоровья (0 - здоров, 1 - травмирован): ", 0, 1);
                bool isInjured = (injuredVal == 1);

                if (roleChoice == 3)
                {
                    char position[STR_LEN] = {};
                    readNonEmptyString("Введите амплуа (Защитник/Полузащитник/Нападающий): ", position, STR_LEN);
                    int goals = readIntInRange("Введите количество забитых мячей (0 - 1000): ", 0, 1000);
                    int assists = readIntInRange("Введите количество передач (0 - 1000): ", 0, 1000);
                    list.push_back(new FieldPlayer(id, surname, name, age, salary, contractEnd,
                        number, matches, isInjured, position, goals, assists));
                }
                else
                {
                    int conceded = readIntInRange("Введите пропущенные мячи (0 - 1000): ", 0, 1000);
                    int saves = readIntInRange("Введите количество отраженных ударов (0 - 5000): ", 0, 5000);
                    list.push_back(new Goalkeeper(id, surname, name, age, salary, contractEnd,
                        number, matches, isInjured, conceded, saves));
                }
            }
            club.staff_count = list.getCount();
            std::cout << "Персона успешно добавлена в очередь!\n";
        }
    }
}

void clearClubList(Queue<Person*>& list)                               // освобождение памяти объектов перед уничтожением очереди
{
    item<Person*>* cur = list.getBegin();
    while (cur != nullptr)
    {
        delete cur->data;
        cur = cur->next;
    }
}

void addRecord(Queue<Person*>& list, ClubInfo& club, Stack<UndoAction>& undoStack) // добавление новой записи в очередь
{
    if (list.getCount() >= 100)
    {
        std::cout << "Ошибка: достигнуто максимальное количество записей (100)!\n";
        return;
    }

    std::cout << "\n--- Добавление новой записи ---\n";
    std::cout << "Выберите роль:\n"
        << "1. Руководство\n"
        << "2. Тренерский штаб\n"
        << "3. Полевой игрок\n"
        << "4. Вратарь\n";
    int roleChoice = readIntInRange("Ваш выбор: ", 1, 4);

    int id = 0;
    while (true)
    {
        id = readIntInRange("Введите уникальный ID (1 - 9999): ", 1, 9999);
        if (!isIdExists(list, id))
            break;
        std::cout << "Ошибка: персона с таким ID уже существует в очереди!\n";
    }

    char surname[STR_LEN] = {};
    char name[STR_LEN] = {};
    char contractEnd[STR_LEN] = {};
    readNonEmptyString("Введите фамилию: ", surname, STR_LEN);
    readNonEmptyString("Введите имя: ", name, STR_LEN);
    int age = readIntInRange("Введите возраст (16 - 75): ", MIN_AGE, MAX_AGE);

    double currentPayroll = calculateTotalPayroll(list);
    double salary = 0.0;
    while (true)
    {
        salary = readPositiveDouble("Введите заработную плату (BYN): ");
        if (currentPayroll + salary <= club.total_budget)
            break;
        std::cout << "Ошибка: превышен общий бюджет клуба (" << club.total_budget
            << " BYN). Текущий зарплатный фонд: " << currentPayroll << " BYN!\n";
    }
    readNonEmptyString("Введите дату окончания контракта (ДД.ММ.ГГГГ): ", contractEnd, STR_LEN);

    Person* newPerson = nullptr;

    if (roleChoice == 1 || roleChoice == 2)
    {
        const char* roleStr = (roleChoice == 1) ? "Руководство" : "Тренер";
        char title[STR_LEN] = {};
        readNonEmptyString("Введите должность / категорию лицензии: ", title, STR_LEN);
        newPerson = new Staff(id, surname, name, age, salary, contractEnd, roleStr, title);
    }
    else
    {
        int number = 0;
        while (true)
        {
            number = readIntInRange("Введите игровой номер (1 - 99): ", MIN_NUMBER, MAX_NUMBER);
            if (!isNumberUsed(list, number))
                break;
            std::cout << "Ошибка: игровой номер " << number << " уже занят другим футболистом!\n";
        }
        int matches = readIntInRange("Введите количество матчей (0 - 2000): ", 0, 2000);
        int injuredVal = readIntInRange("Статус здоровья (0 - здоров, 1 - травмирован): ", 0, 1);
        bool isInjured = (injuredVal == 1);

        if (roleChoice == 3)
        {
            char position[STR_LEN] = {};
            readNonEmptyString("Введите амплуа (Защитник/Полузащитник/Нападающий): ", position, STR_LEN);
            int goals = readIntInRange("Введите количество забитых мячей (0 - 1000): ", 0, 1000);
            int assists = readIntInRange("Введите количество передач (0 - 1000): ", 0, 1000);
            newPerson = new FieldPlayer(id, surname, name, age, salary, contractEnd,
                number, matches, isInjured, position, goals, assists);
        }
        else
        {
            int conceded = readIntInRange("Введите пропущенные мячи (0 - 1000): ", 0, 1000);
            int saves = readIntInRange("Введите количество отраженных ударов (0 - 5000): ", 0, 5000);
            newPerson = new Goalkeeper(id, surname, name, age, salary, contractEnd,
                number, matches, isInjured, conceded, saves);
        }
    }

    int insertMode = readIntInRange("Куда добавить запись (1 - в конец, 2 - в начало): ", 1, 2);
    if (insertMode == 2)
        list.push_front(newPerson);
    else
        list.push_back(newPerson);

    item<Person*>* addedNode = list.find(newPerson);                    // узел для возможной отмены
    undoStack.push(UndoAction(UNDO_ADD, addedNode, nullptr, 0));

    club.staff_count = list.getCount();
    std::cout << "Запись успешно добавлена "
        << (insertMode == 2 ? "в начало" : "в конец") << " очереди!\n";
}

void editRecord(Queue<Person*>& list, const ClubInfo& club, Stack<UndoAction>& undoStack) // редактирование записи по ID
{
    if (list.getCount() == 0)
    {
        std::cout << "Очередь персонала пуста!\n";
        return;
    }

    int id = readIntInRange("Введите ID редактируемой записи: ", 1, 9999);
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

    Person* prevSnapshot = target->clone();                             // снимок состояния до правки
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
            readNonEmptyString("Введите новую фамилию: ", surname, STR_LEN);
            target->setSurname(surname);
            std::cout << "Фамилия успешно изменена!\n";
        }
        else if (choice == 2)
        {
            char name[STR_LEN] = {};
            readNonEmptyString("Введите новое имя: ", name, STR_LEN);
            target->setName(name);
            std::cout << "Имя успешно изменено!\n";
        }
        else if (choice == 3)
        {
            int age = readIntInRange("Введите новый возраст (16 - 75): ", MIN_AGE, MAX_AGE);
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
            readNonEmptyString("Введите новую дату контракта (ДД.ММ.ГГГГ): ", contractEnd, STR_LEN);
            target->setContractEnd(contractEnd);
            std::cout << "Дата контракта успешно изменена!\n";
        }
        else if (choice == 6 && st != nullptr)
        {
            int roleChoice = readIntInRange("Новая категория (1 - Руководство, 2 - Тренер): ", 1, 2);
            st->setRole(roleChoice == 1 ? "Руководство" : "Тренер");
            std::cout << "Категория успешно изменена!\n";
        }
        else if (choice == 6 && pl != nullptr)
        {
            int newNumber = 0;
            while (true)
            {
                newNumber = readIntInRange("Введите новый игровой номер (1 - 99): ",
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
            readNonEmptyString("Введите новую должность / лицензию: ", title, STR_LEN);
            st->setTitle(title);
            std::cout << "Должность успешно изменена!\n";
        }
        else if (choice == 7 && pl != nullptr)
        {
            int matches = readIntInRange("Введите новое количество матчей (0 - 2000): ", 0, 2000);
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
            readNonEmptyString("Введите новое амплуа: ", position, STR_LEN);
            fp->setPosition(position);
            std::cout << "Амплуа успешно изменено!\n";
        }
        else if (choice == 9 && gk != nullptr)
        {
            int conceded = readIntInRange("Введите новое количество пропущенных мячей (0 - 1000): ", 0, 1000);
            gk->setConcededGoals(conceded);
            std::cout << "Пропущенные мячи успешно изменены!\n";
        }
        else if (choice == 10 && fp != nullptr)
        {
            int goals = readIntInRange("Введите новое количество забитых мячей (0 - 1000): ", 0, 1000);
            fp->setGoals(goals);
            std::cout << "Забитые голы успешно изменены!\n";
        }
        else if (choice == 10 && gk != nullptr)
        {
            int saves = readIntInRange("Введите новое количество сейвов (0 - 5000): ", 0, 5000);
            gk->setSaves(saves);
            std::cout << "Отраженные удары успешно изменены!\n";
        }
        else if (choice == 11 && fp != nullptr)
        {
            int assists = readIntInRange("Введите новое количество передач (0 - 1000): ", 0, 1000);
            fp->setAssists(assists);
            std::cout << "Голевые передачи успешно изменены!\n";
        }

    } while (choice != 0);

    if (changed)
    {
        item<Person*>* editedNode = list.find(target);                  // узел с изменённой записью
        undoStack.push(UndoAction(UNDO_EDIT, editedNode, prevSnapshot, 0));
    }
    else
    {
        delete prevSnapshot;                                            // снимок не понадобился
    }

    std::cout << "Редактирование записи завершено.\n";
}

void deleteRecord(Queue<Person*>& list, ClubInfo& club, Stack<UndoAction>& undoStack) // удаление записи из очереди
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
        int id = readIntInRange("Введите ID удаляемой записи: ", 1, 9999);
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
}

void undoLastOperation(Queue<Person*>& list, ClubInfo& club, Stack<UndoAction>& undoStack) // отмена последней операции
{
    if (undoStack.isEmpty())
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
}

void clearUndoStack(Stack<UndoAction>& undoStack)                       // очистка стека отмены при выходе
{
    while (!undoStack.isEmpty())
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
    item<Person*>* cur = list.getBegin();                               // текущий узел очереди

    if (mode == 1)                                                      // поиск по подстроке фамилии
    {
        char query[STR_LEN] = {};
        readNonEmptyString("Введите фамилию или её часть: ", query, STR_LEN);

        while (cur != nullptr)
        {
            if (cur->data != nullptr && strstr(cur->data->getSurname(), query) != nullptr)
            {
                printRecord(cur->data);                                 // вывод найденной записи
                foundCount++;
            }
            cur = cur->next;
        }
    }
    else if (mode == 2)                                                 // поиск сотрудников по категории
    {
        int roleChoice = readIntInRange("Категория (1 - Руководство, 2 - Тренер): ", 1, 2);
        const char* role = (roleChoice == 1) ? "Руководство" : "Тренер"; // текстовая метка категории

        while (cur != nullptr)
        {
            Staff* st = dynamic_cast<Staff*>(cur->data);                // проверка на сотрудника
            if (st != nullptr && strcmp(st->getRole(), role) == 0)
            {
                printRecord(cur->data);                                 // вывод найденной записи
                foundCount++;
            }
            cur = cur->next;
        }
    }
    else if (mode == 3)                                                 // поиск полевых игроков по амплуа
    {
        char query[STR_LEN] = {};
        readNonEmptyString("Введите амплуа или его часть: ", query, STR_LEN);

        while (cur != nullptr)
        {
            FieldPlayer* fp = dynamic_cast<FieldPlayer*>(cur->data);    // вратарей здесь не учитываем
            if (fp != nullptr && strstr(fp->getPosition(), query) != nullptr)
            {
                printRecord(cur->data);                                 // вывод найденной записи
                foundCount++;
            }
            cur = cur->next;
        }
    }
    else                                                                // вывод всех вратарей команды
    {
        while (cur != nullptr)
        {
            Goalkeeper* gk = dynamic_cast<Goalkeeper*>(cur->data);      // проверка на вратаря
            if (gk != nullptr)
            {
                printRecord(gk);                                        // вывод найденной записи
                foundCount++;
            }
            cur = cur->next;
        }
    }

    if (foundCount == 0)
        std::cout << "Записи по заданному параметру не найдены!\n";
    else
        std::cout << "Найдено записей: " << foundCount << "\n";         // итог поиска
}

static bool isSwapNeeded(const Person* first, const Person* second, int criterion) // нужен ли обмен элементов
{
    if (criterion == 1)                                                 // возраст по возрастанию
        return first->getAge() > second->getAge();

    if (criterion == 2)                                                 // оклад по убыванию
        return first->getSalary() < second->getSalary();

    const Player* pl1 = dynamic_cast<const Player*>(first);             // рейтинг есть только у игроков
    const Player* pl2 = dynamic_cast<const Player*>(second);
    double rating1 = (pl1 != nullptr) ? pl1->calculateRating() : 0.0;   // у сотрудников рейтинг нулевой
    double rating2 = (pl2 != nullptr) ? pl2->calculateRating() : 0.0;
    return rating1 < rating2;                                           // рейтинг по убыванию
}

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

    int count = list.getCount();                                        // количество записей
    item<Person*>** nodes = new item<Person*>*[count];                  // массив узлов для перестановки

    int index = 0;
    while (list.getBegin() != nullptr)                                  // отсоединение всех узлов очереди
    {
        nodes[index] = list.detach(list.getBegin());                    // данные при этом не меняются
        index++;
    }

    for (int i = 0; i < count - 1; i++)                                 // пузырьковая сортировка узлов
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (isSwapNeeded(nodes[j]->data, nodes[j + 1]->data, criterion))
            {
                item<Person*>* temp = nodes[j];                         // временная переменная для обмена
                nodes[j] = nodes[j + 1];
                nodes[j + 1] = temp;
            }
        }
    }

    for (int i = 0; i < count; i++)                                     // возврат узлов в новом порядке
        list.attachAt(list.getCount(), nodes[i]);

    delete[] nodes;                                                     // освобождение вспомогательного массива
    std::cout << "Сортировка выполнена успешно!\n";
    showByCategory(list, 1);                                            // показ отсортированного состава
}

void showFinanceSummary(const Queue<Person*>& list, const ClubInfo& club) // консольная финансовая сводка
{
    double totalSalary = 0.0;                                           // общий фонд оплаты труда
    int staffCount = 0;                                                 // количество сотрудников
    int playersCount = 0;                                               // количество игроков
    int contracts2026 = 0;                                              // контракты до 2026 года

    item<Person*>* cur = list.getBegin();
    while (cur != nullptr)                                              // сбор статистики по всем записям
    {
        totalSalary += cur->data->getSalary();

        if (dynamic_cast<Staff*>(cur->data) != nullptr)
            staffCount++;                                               // сотрудник клуба
        else if (dynamic_cast<Player*>(cur->data) != nullptr)
            playersCount++;                                             // игрок команды

        if (strstr(cur->data->getContractEnd(), "2026") != nullptr)
            contracts2026++;                                            // истекающий контракт

        cur = cur->next;
    }

    std::cout << "\n========== ФИНАНСОВАЯ СВОДКА КЛУБА ==========\n";
    std::cout << "Клуб              : " << club.club_name << "\n";
    std::cout << "Годовой бюджет    : " << std::fixed << std::setprecision(2) << club.total_budget << " BYN\n";
    std::cout << "Фонд оплаты труда : " << totalSalary << " BYN\n";

    if (club.total_budget >= totalSalary)
        std::cout << "Состояние бюджета : профицит +" << club.total_budget - totalSalary << " BYN\n";
    else
        std::cout << "Состояние бюджета : дефицит " << club.total_budget - totalSalary << " BYN\n";

    std::cout << "Сотрудников       : " << staffCount << "\n";
    std::cout << "Игроков           : " << playersCount << "\n";
    std::cout << "Контракты до 2026 : " << contracts2026 << "\n";

    cur = list.getBegin();                                              // список истекающих контрактов
    while (cur != nullptr)
    {
        if (strstr(cur->data->getContractEnd(), "2026") != nullptr)
        {
            std::cout << "  - " << cur->data->getSurname() << " " << cur->data->getName()
                << " (" << cur->data->getContractEnd() << ")\n";
        }
        cur = cur->next;
    }
    std::cout << "==============================================\n";
}

void showMatchSquad(const Queue<Person*>& list)                         // консольная заявка на матч
{
    int maxCount = list.getCount();                                     // верхняя граница заявки
    Player** healthy = new Player*[maxCount];                           // массив здоровых игроков
    int healthyCount = 0;                                               // количество здоровых игроков

    item<Person*>* cur = list.getBegin();
    while (cur != nullptr)                                              // отбор здоровых игроков
    {
        Player* pl = dynamic_cast<Player*>(cur->data);
        if (pl != nullptr && !pl->getIsInjured())
        {
            healthy[healthyCount] = pl;
            healthyCount++;
        }
        cur = cur->next;
    }

    if (healthyCount == 0)
    {
        std::cout << "В заявку не попал ни один здоровый игрок!\n";
        delete[] healthy;                                               // освобождение массива
        return;
    }

    for (int i = 0; i < healthyCount - 1; i++)                          // сортировка по рейтингу
    {
        for (int j = 0; j < healthyCount - i - 1; j++)
        {
            if (healthy[j]->calculateRating() < healthy[j + 1]->calculateRating())
            {
                Player* temp = healthy[j];                              // временная переменная для обмена
                healthy[j] = healthy[j + 1];
                healthy[j + 1] = temp;
            }
        }
    }

    int limit = (healthyCount < 18) ? healthyCount : 18;                // не более 18 игроков в заявке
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
        const char* status = (i < 11) ? "Основа" : "Запас";             // первые 11 игроков - основа
        std::cout << std::setw(10) << status
            << std::setw(22) << healthy[i]->getSurname()
            << std::setw(16) << healthy[i]->getName()
            << std::setw(8) << healthy[i]->getNumber()
            << std::fixed << std::setprecision(2) << healthy[i]->calculateRating() << "\n";
    }
    std::cout << "Всего в заявке: " << limit << " игроков.\n";

    delete[] healthy;                                                   // освобождение вспомогательного массива
}

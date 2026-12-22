#include "Menu.h"
#include "Algorithm.h"
#include "Algorithm.cpp"
#include "Staff.h"
#include "FieldPlayer.h"
#include "GoalKeeper.h"
#include "ClubService.h"
#include "Exceptions.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdio>
#include <vector>
#include "Input.h"
#include "Validation.h"

static void printSeparator(int length)                                  // печать разделительной линии таблицы
{
    for (int i = 0; i < length; i++)
        std::cout << '-';
    std::cout << "\n";
}


void showByCategory(const Queue<Person*>& list, int category)          // печать списка с фильтрацией по категории
{
    if (list.getCount() == 0)
    {
        setColor(COLOR_ERROR);
        std::cout << "Очередь персонала пуста!\n";
        setColor(COLOR_DEFAULT);
        return;
    }

    struct CategoryView                                                 // описание одной категории просмотра
    {
        int category;                                                   // номер категории в меню (2..5)
        const char* title;                                              // заголовок раздела
        void (*printHeader)();                                          // печать шапки таблицы
        bool (*matches)(const Person*);                                 // лямбда-предикат отбора записей
    };

    // 1 - Все, 2 - Руководство, 3 - Тренеры, 4 - Полевые игроки, 5 - Вратари
    const CategoryView views[] =
    {
        { 2, "[РУКОВОДСТВО КЛУБА]", []() { Staff::printHeader(); },
            [](const Person* person)
            {
                const Staff* staff = dynamic_cast<const Staff*>(person);
                return staff != nullptr && strcmp(staff->getRole(), ROLE_MANAGEMENT_TEXT) == 0;
            } },
        { 3, "[ТРЕНЕРСКИЙ ШТАБ]", []() { Staff::printHeader(); },
            [](const Person* person)
            {
                const Staff* staff = dynamic_cast<const Staff*>(person);
                return staff != nullptr && strcmp(staff->getRole(), ROLE_COACH_TEXT) == 0;
            } },
        { 4, "[ПОЛЕВЫЕ ИГРОКИ]", []() { Player::printHeader(false); },
            [](const Person* person) { return dynamic_cast<const FieldPlayer*>(person) != nullptr; } },
        { 5, "[ВРАТАРИ КОМАНДЫ]", []() { Player::printHeader(true); },
            [](const Person* person) { return dynamic_cast<const Goalkeeper*>(person) != nullptr; } }
    };

    for (const CategoryView& view : views)                              // единый цикл вместо четырёх дублей
    {
        if (category != 1 && category != view.category)
            continue;

        bool headerPrinted = false;
        for (Person* person : list)
        {
            if (!view.matches(person))
                continue;
            if (!headerPrinted)
            {
                setColor(COLOR_HEADER);                                 // бирюзовый заголовок категории
                std::cout << "\n" << view.title << "\n";
                setColor(COLOR_DEFAULT);
                view.printHeader();
                headerPrinted = true;
            }
            person->printInfo();
        }
    }
    std::cout << "\nВсего записей в очереди: " << list.getCount() << "\n";
}


static void printRowColored(const Person* person)                     // строка результата с цветом статуса здоровья
{
    const Player* player = dynamic_cast<const Player*>(person);
    if (player != nullptr)
        setColor(player->getIsInjured() ? COLOR_ERROR : COLOR_OK);    // травмирован — красный, здоров — зелёный
    if(person != nullptr)
        person->printInfo();
    setColor(COLOR_DEFAULT);
}

template <class T, class Predicate>
static int searchAndPrint(const Queue<Person*>& list, const Predicate& predicate) // шаблонный поиск и вывод совпадений
{
    std::vector<T*> matches = Algorithm::findAll<Person, T>(list, predicate); // отбор через Algorithm

    std::vector<const Person*> staffGroup, fieldGroup, goalkeeperGroup;  // группировка находок по типу (dynamic_cast)
    for (std::size_t i = 0; i < matches.size(); i++)
    {
        const Person* person = matches[i];
        if (dynamic_cast<const Goalkeeper*>(person) != nullptr)
            goalkeeperGroup.push_back(person);
        else if (dynamic_cast<const FieldPlayer*>(person) != nullptr)
            fieldGroup.push_back(person);
        else if (dynamic_cast<const Staff*>(person) != nullptr)
            staffGroup.push_back(person);
    }

    if (!staffGroup.empty())                                            // шапка печатается один раз на группу
    {
        std::cout << "\n";
        Staff::printHeader();
        for (std::size_t i = 0; i < staffGroup.size(); i++)
            printRowColored(staffGroup[i]);
    }
    if (!fieldGroup.empty())
    {
        std::cout << "\n";
        Player::printHeader(false);
        for (std::size_t i = 0; i < fieldGroup.size(); i++)
            printRowColored(fieldGroup[i]);
    }
    if (!goalkeeperGroup.empty())
    {
        std::cout << "\n";
        Player::printHeader(true);
        for (std::size_t i = 0; i < goalkeeperGroup.size(); i++)
            printRowColored(goalkeeperGroup[i]);
    }
    return static_cast<int>(matches.size());
}


static void echoSet(const char* name, const char* value)               // зелёное эхо: критерий задан
{
    setColor(COLOR_OK);
    std::cout << "  + " << name << ": " << value << "\n";
    setColor(COLOR_DEFAULT);
}


static void echoSkip(const char* name)                                 // жёлтое эхо: критерий пропущен
{
    setColor(COLOR_LOGO);
    std::cout << "  - " << name << ": пропущен\n";
    setColor(COLOR_DEFAULT);
}


static int dateToInt(const char* date)                                 // дата ДД.ММ.ГГГГ -> число ГГГГММДД для сравнения
{
    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');
    int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');
    return year * 10000 + month * 100 + day;
}


static char toLowerChar(char c)                                          // перевод символа в нижний регистр (ASCII + русские CP1251)
{
    unsigned char uc = static_cast<unsigned char>(c);
    if (uc >= 'A' && uc <= 'Z')
        return static_cast<char>(uc + 0x20);                             // A-Z -> a-z
    if (uc >= 0xC0 && uc <= 0xDF)
        return static_cast<char>(uc + 0x20);                             // А-Я -> а-я (CP1251)
    if (uc == 0xA8)
        return static_cast<char>(0xB8);                                  // Ё -> ё
    return c;
}

static void toLowerString(const char* source, char* dest)                // копия строки в нижнем регистре
{
    strncpy_s(dest, FULL_NAME_LEN, source, _TRUNCATE);
    for (int i = 0; dest[i] != '\0'; i++)
        dest[i] = toLowerChar(dest[i]);
}

static bool containsNoCase(const char* text, const char* fragment)       // поиск подстроки без учёта регистра
{
    char textLower[FULL_NAME_LEN] = {};
    char fragmentLower[FULL_NAME_LEN] = {};
    toLowerString(text, textLower);
    toLowerString(fragment, fragmentLower);
    return strstr(textLower, fragmentLower) != nullptr;
}

static bool equalsNoCase(const char* text, const char* fragment)         // точное совпадение строк без учёта регистра
{
    char textLower[FULL_NAME_LEN] = {};
    char fragmentLower[FULL_NAME_LEN] = {};
    toLowerString(text, textLower);
    toLowerString(fragment, fragmentLower);
    return strcmp(textLower, fragmentLower) == 0;
}

static bool matchesPosition(const Person* person, const char* query)   // амплуа/категория: точное совпадение без учёта регистра
{
    const Staff* staff = dynamic_cast<const Staff*>(person);
    if (staff != nullptr)
        return equalsNoCase(staff->getRole(), query) || equalsNoCase(staff->getTitle(), query);
    const FieldPlayer* fieldPlayer = dynamic_cast<const FieldPlayer*>(person);
    if (fieldPlayer != nullptr)
        return equalsNoCase(fieldPlayer->getPosition(), query);
    const Goalkeeper* goalkeeper = dynamic_cast<const Goalkeeper*>(person);
    if (goalkeeper != nullptr)
        return equalsNoCase(ROLE_GOALKEEPER_TEXT, query);
    return false;
}


static bool readOptionalInt(const char* prompt, const char* name, int minVal, int maxVal, int& outValue) // int, Enter = пропуск
{
    char buffer[32] = {};
    while (true)
    {
        if (!readOptionalString(prompt, buffer, sizeof(buffer)))
        {
            echoSkip(name);
            return false;
        }
        try
        {
            outValue = validation::parseInt(buffer, minVal, maxVal, "filter");
            char shown[32] = {};
            sprintf_s(shown, "%d", outValue);
            echoSet(name, shown);
            return true;
        }
        catch (const InputException& error)
        {
            setColor(COLOR_ERROR);
            std::cout << "Ошибка: " << error.what() << "!\n";
            setColor(COLOR_DEFAULT);
        }
    }
}


static bool readOptionalDouble(const char* prompt, const char* name, double& outValue) // double, Enter = пропуск
{
    char buffer[32] = {};
    while (true)
    {
        if (!readOptionalString(prompt, buffer, sizeof(buffer)))
        {
            echoSkip(name);
            return false;
        }
        try
        {
            outValue = validation::parseDouble(buffer, true, "filter");
            char shown[32] = {};
            sprintf_s(shown, "%.2f", outValue);
            echoSet(name, shown);
            return true;
        }
        catch (const InputException& error)
        {
            setColor(COLOR_ERROR);
            std::cout << "Ошибка: " << error.what() << "!\n";
            setColor(COLOR_DEFAULT);
        }
    }
}


static bool readOptionalDate(const char* prompt, const char* name, char* outDate) // дата с проверкой, Enter = пропуск
{
    while (true)
    {
        if (!readOptionalString(prompt, outDate, STR_LEN))
        {
            echoSkip(name);
            return false;
        }
        try
        {
            validation::checkDate(outDate, "contract");
            echoSet(name, outDate);
            return true;
        }
        catch (const InputException& error)
        {
            setColor(COLOR_ERROR);
            std::cout << "Ошибка: " << error.what() << "!\n";
            setColor(COLOR_DEFAULT);
        }
    }
}


static bool readOptionalPosition(char* outPosition)                    // амплуа/категория с валидацией, Enter = пропуск
{
    while (true)
    {
        if (!readOptionalString("Амплуа/категория: ", outPosition, STR_LEN))
        {
            echoSkip("амплуа/категория");
            return false;
        }
        try
        {
            validation::checkTitleText(outPosition, "position");
            char shown[STR_LEN + 8] = {};
            sprintf_s(shown, "«%s»", outPosition);
            echoSet("амплуа/категория", shown);
            return true;
        }
        catch (const InputException& error)
        {
            setColor(COLOR_ERROR);
            std::cout << "Ошибка: " << error.what() << "!\n";
            setColor(COLOR_DEFAULT);
        }
    }
}


static int searchCombined(const Queue<Person*>& list)                  // комбинированный фильтр по нескольким критериям
{
    char position[STR_LEN] = {};
    int ageMin = MIN_AGE, ageMax = MAX_AGE;
    double salaryMin = 0.0, salaryMax = 0.0;
    char contractLimit[STR_LEN] = {};
    int healthInput = 1;                                                // 1 = здоров, 0 = травмирован
    bool usePosition = false, useAgeMin = false, useAgeMax = false;
    bool useSalaryMin = false, useSalaryMax = false, useContract = false, useHealth = false;

    std::cout << "\nКомбинированный фильтр. Пустой ввод (Enter) — пропустить параметр.\n";

    usePosition = readOptionalPosition(position);

    useAgeMin = readOptionalInt("Возраст от: ", "возраст от", MIN_AGE, MAX_AGE, ageMin);
    useAgeMax = readOptionalInt("Возраст до: ", "возраст до", MIN_AGE, MAX_AGE, ageMax);
    useSalaryMin = readOptionalDouble("Оклад от: ", "оклад от", salaryMin);
    useSalaryMax = readOptionalDouble("Оклад до: ", "оклад до", salaryMax);
    useContract = readOptionalDate("Контракт не позже (ДД.ММ.ГГГГ): ", "контракт не позже", contractLimit);
    useHealth = readOptionalInt("Статус здоровья (1 — здоров, 0 — травмирован): ", "здоровье", 0, 1, healthInput);

    if (!usePosition && !useAgeMin && !useAgeMax && !useSalaryMin && !useSalaryMax && !useContract && !useHealth)
    {
        setColor(COLOR_ERROR);
        std::cout << "Ни один критерий не задан, фильтр не применён.\n";
        setColor(COLOR_DEFAULT);
        return -1;
    }

    const int contractKey = useContract ? dateToInt(contractLimit) : 0;
    return searchAndPrint<Person>(list, [&](const Person* person)
    {
        if (person == nullptr)
            return false;
        if (usePosition && !matchesPosition(person, position))
            return false;
        if (useAgeMin && person->getAge() < ageMin)
            return false;
        if (useAgeMax && person->getAge() > ageMax)
            return false;
        if (useSalaryMin && person->getSalary() < salaryMin)
            return false;
        if (useSalaryMax && person->getSalary() > salaryMax)
            return false;
        if (useContract && dateToInt(person->getContractEnd()) > contractKey)
            return false;
        if (useHealth)                                                  // критерий здоровья применяется к игрокам
        {
            const Player* player = dynamic_cast<const Player*>(person);
            if (player == nullptr)
                return false;                                           // у сотрудников статуса здоровья нет
            if (player->getIsInjured() == (healthInput == 1))
                return false;                                           // 1=здоров, 0=травмирован
        }
        return true;
    });
}


void searchRecords(const Queue<Person*>& list)                          // поиск записей по заданному параметру
{
    if (list.getCount() == 0)
    {
        setColor(COLOR_ERROR);
        std::cout << "Очередь персонала пуста!\n";
        setColor(COLOR_DEFAULT);
        return;
    }

    std::cout << "\nПараметры поиска:\n";
    std::cout << "1. По фамилии\n";
    std::cout << "2. По категории сотрудника\n";
    std::cout << "3. По амплуа полевого игрока\n";
    std::cout << "4. Все вратари команды\n";
    std::cout << "5. Комбинированный фильтр\n";
    std::cout << "0. Отмена\n";
    int mode = readIntInRange("Ваш выбор", 0, 5);                       // выбор режима поиска

    if (mode == 0)
    {
        std::cout << "Поиск отменен.\n";
        return;
    }

    char query[STR_LEN] = {};
    int foundCount = 0;                                                 // количество найденных записей

    // лямбды режимов поиска
    auto searchBySurname = [&]()
    {
        readValidatedString("Введите фамилию или её часть: ", query, STR_LEN, validation::checkPersonText, "surname");
        return searchAndPrint<Person>(list, [&query](const Person* person)
        {
            return person != nullptr && containsNoCase(person->getSurname(), query);
        });
    };

    auto searchByRole = [&]()
    {
        int roleChoice = readIntInRange("Категория (1 - Руководство, 2 - Тренер)", 1, 2);
        const char* role = (roleChoice == 1) ? ROLE_MANAGEMENT_TEXT : ROLE_COACH_TEXT;
        return searchAndPrint<Staff>(list, [role](const Staff* staff)
        {
            return staff != nullptr && strcmp(staff->getRole(), role) == 0;
        });
    };

    auto searchByPosition = [&]()
    {
        readValidatedString("Введите амплуа: ", query, STR_LEN, validation::checkPersonText, "position");
        return searchAndPrint<FieldPlayer>(list, [&query](const FieldPlayer* player)
        {
            return player != nullptr && equalsNoCase(player->getPosition(), query);
        });
    };

    auto searchGoalkeepers = [&]()
    {
        return searchAndPrint<Goalkeeper>(list, [](const Goalkeeper* player)
        {
            return player != nullptr;
        });
    };

    switch (mode)                                                       // выбор режима поиска лямбдой
    {
        case 1: foundCount = searchBySurname(); break;
        case 2: foundCount = searchByRole(); break;
        case 3: foundCount = searchByPosition(); break;
        case 5:
            foundCount = searchCombined(list);
            if (foundCount < 0)
                return;                                                 // ни один критерий не задан 
            break;
        default: foundCount = searchGoalkeepers(); break;
    }

    std::cout << "\n";                                                  // пустая строка перед итогом поиска
    if (foundCount == 0)                                                // ничего не найдено — красное сообщение
    {
        setColor(COLOR_ERROR);
        std::cout << "Записи по заданному параметру не найдены!\n";
        setColor(COLOR_DEFAULT);
    }
    else                                                                // итог поиска — зелёный
    {
        setColor(COLOR_OK);
        std::cout << "Найдено записей: " << foundCount << "\n";
        setColor(COLOR_DEFAULT);
    }

    char message[128] = {};
    sprintf_s(message, "Поиск записей: найдено %d", foundCount);
    logAction(message);                                                 // фиксация поиска в журнале
}


struct PersonCompare                                                    // компаратор для сортировки персон
{
    int criterion;                                                      // выбранный критерий сортировки (1..6)

    bool operator()(Person* const& first, Person* const& second) const  // сравнение двух записей
    {
        if (criterion == 1)                                             // возраст по возрастанию
            return first->getAge() < second->getAge();
        if (criterion == 2)                                             // возраст по убыванию
            return first->getAge() > second->getAge();
        if (criterion == 3)                                             // оклад по возрастанию
            return first->getSalary() < second->getSalary();
        if (criterion == 4)                                             // оклад по убыванию
            return first->getSalary() > second->getSalary();

        const Player* pl1 = dynamic_cast<const Player*>(first);         // рейтинг есть только у игроков
        const Player* pl2 = dynamic_cast<const Player*>(second);
        double rating1 = (pl1 != nullptr) ? pl1->calculateRating() : 0.0; // у сотрудников рейтинг нулевой
        double rating2 = (pl2 != nullptr) ? pl2->calculateRating() : 0.0;
        if (criterion == 5)                                             // рейтинг по возрастанию
            return rating1 < rating2;
        return rating1 > rating2;                                       // рейтинг по убыванию (6)
    }
};


void sortRecords(Queue<Person*>& list, std::stack<UndoAction>& undoStack) // сортировка очереди по выбранному критерию
{
    if (list.getCount() < 2)
    {
        std::cout << "Недостаточно записей для сортировки!\n";
        return;
    }

    std::cout << "\nКритерии сортировки:\n";
    std::cout << "1. Возраст (по возрастанию)\n";
    std::cout << "2. Возраст (по убыванию)\n";
    std::cout << "3. Заработная плата (по возрастанию)\n";
    std::cout << "4. Заработная плата (по убыванию)\n";
    std::cout << "5. Игровой рейтинг (по возрастанию)\n";
    std::cout << "6. Игровой рейтинг (по убыванию)\n";
    std::cout << "0. Отмена\n";
    int criterion = readIntInRange("Ваш выбор", 0, 6);                // выбор критерия и направления

    if (criterion == 0)
    {
        std::cout << "Сортировка отменена.\n";
        return;
    }

    PersonCompare compare = { criterion };
    Algorithm::sortQueue<Person*>(list, compare);                      // сортировка через Algorithm и std::sort
    clearUndoStack(undoStack);                                          // узлы перестроены: старая история отмен недействительна
    std::cout << "Сортировка выполнена успешно! История отмен очищена.\n";
    const char* criterionTexts[] = {                                   // подписи применённого критерия
        "возрасту (по возрастанию)", "возрасту (по убыванию)",
        "заработной плате (по возрастанию)", "заработной плате (по убыванию)",
        "игровому рейтингу (по возрастанию)", "игровому рейтингу (по убыванию)" };
    setColor(COLOR_HEADER);                                            // бирюзовая подпись над таблицами
    std::cout << "\nСостав клуба, отсортированный по " << criterionTexts[criterion - 1] << ":\n";
    setColor(COLOR_DEFAULT);
    showByCategory(list, 1);                                            // показ отсортированного состава
}


void showFinanceSummary(const Queue<Person*>& list, const ClubInfo& club) // консольная финансовая сводка
{
    FinanceStats stats = collectFinanceStats(list);                     // единый расчет показателей

    setColor(COLOR_HEADER);                                             // бирюзовый заголовок сводки
    std::cout << "\n========== ФИНАНСОВАЯ СВОДКА КЛУБА ==========\n";
    setColor(COLOR_DEFAULT);
    std::cout << "Клуб              : " << club.club_name << "\n";
    setColor(COLOR_LOGO);                                               // денежные суммы — жёлтым
    std::cout << "Годовой бюджет    : " << std::fixed << std::setprecision(2) << club.total_budget << " BYN\n";
    std::cout << "Фонд оплаты труда : " << stats.total_salary << " BYN\n";
    setColor(COLOR_DEFAULT);

    if (club.total_budget >= stats.total_salary)                        // профицит — зелёный, дефицит — красный
    {
        setColor(COLOR_OK);
        std::cout << "Состояние бюджета : профицит +" << club.total_budget - stats.total_salary << " BYN\n";
    }
    else
    {
        setColor(COLOR_ERROR);
        std::cout << "Состояние бюджета : дефицит " << club.total_budget - stats.total_salary << " BYN\n";
    }
    setColor(COLOR_DEFAULT);

    std::cout << "Сотрудников       : " << stats.staff_count << "\n";
    std::cout << "Игроков           : " << stats.players_count << "\n";
    std::cout << "Контракты до " << getCurrentYear() << " : " << stats.expiring_contracts.size() << "\n";

    for (Person* person : stats.expiring_contracts)                     // список истекающих контрактов
    {
        std::cout << "  - " << person->getSurname() << " " << person->getName()
            << " (" << person->getContractEnd() << ")\n";
    }
    setColor(COLOR_HEADER);
    std::cout << "==============================================\n";
    setColor(COLOR_DEFAULT);
}


void showMatchSquad(const Queue<Person*>& list)                         // консольная заявка на матч
{
    std::vector<Player*> squad = buildMatchSquad(list);                 // единый отбор и сортировка состава

    if (squad.empty())
    {
        setColor(COLOR_ERROR);
        std::cout << "В заявку не попал ни один здоровый игрок!\n";
        setColor(COLOR_DEFAULT);
        return;
    }

    int limit = static_cast<int>(squad.size());                         // состав уже ограничен лимитом
    setColor(COLOR_HEADER);                                             // бирюзовый заголовок заявки
    std::cout << "\n========== ЗАЯВКА НА МАТЧ ==========\n";
    setColor(COLOR_DEFAULT);
    std::cout << std::left
        << std::setw(10) << "Статус"
        << std::setw(22) << "Фамилия"
        << std::setw(16) << "Имя"
        << std::setw(16) << "Амплуа"
        << std::setw(8) << "Номер"
        << "Рейтинг\n";
    printSeparator(79);

    for (int i = 0; i < limit; i++)
    {
        const char* status = (i < MAX_STARTING_LINEUP) ? "Основа" : "Запас"; // первые 11 игроков - основа
        setColor(i < MAX_STARTING_LINEUP ? COLOR_OK : COLOR_LOGO);      // основа — зелёным, запас — жёлтым
        std::cout << std::setw(10) << status
            << std::setw(22) << squad[i]->getSurname()
            << std::setw(16) << squad[i]->getName()
            << std::setw(16) << playerPosition(squad[i])
            << std::setw(8) << squad[i]->getNumber()
            << std::fixed << std::setprecision(2) << squad[i]->calculateRating() << "\n";
    }
    setColor(COLOR_DEFAULT);
    std::cout << "Всего в заявке: " << limit << " игроков.\n";
}


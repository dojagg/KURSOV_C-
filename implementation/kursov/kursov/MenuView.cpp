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
        std::cout << "Очередь персонала пуста!\n";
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
                std::cout << "\n" << view.title << "\n";
                view.printHeader();
                headerPrinted = true;
            }
            person->printInfo();
        }
    }
    std::cout << "\nВсего записей в очереди: " << list.getCount() << "\n";
}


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
    int mode = readIntInRange("Ваш выбор", 0, 4);                       // выбор режима поиска

    if (mode == 0)
    {
        std::cout << "Поиск отменен.\n";
        return;
    }

    char query[STR_LEN] = {};
    int foundCount = 0;                                                 // количество найденных записей

    // лямбды режимов поиска: выбор пункта меню сводится к вызову нужной лямбды
    auto searchBySurname = [&]()
    {
        readNonEmptyString("Введите фамилию или её часть: ", query, STR_LEN);
        return searchAndPrint<Person>(list, [&query](const Person* person)
        {
            return person != nullptr && strstr(person->getSurname(), query) != nullptr;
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
        readNonEmptyString("Введите амплуа или его часть: ", query, STR_LEN);
        return searchAndPrint<FieldPlayer>(list, [&query](const FieldPlayer* player)
        {
            return player != nullptr && strstr(player->getPosition(), query) != nullptr;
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
        default: foundCount = searchGoalkeepers(); break;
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


void sortRecords(Queue<Person*>& list, std::stack<UndoAction>& undoStack) // сортировка очереди по выбранному критерию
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
    int criterion = readIntInRange("Ваш выбор", 0, 3);                // выбор критерия

    if (criterion == 0)
    {
        std::cout << "Сортировка отменена.\n";
        return;
    }

    PersonCompare compare = { criterion };
    Algorithm::sortQueue<Person*>(list, compare);                      // сортировка через Algorithm и std::sort
    clearUndoStack(undoStack);                                          // узлы перестроены: старая история отмен недействительна
    std::cout << "Сортировка выполнена успешно! История отмен очищена.\n";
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
    std::vector<Player*> squad = buildMatchSquad(list);                 // единый отбор и сортировка состава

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


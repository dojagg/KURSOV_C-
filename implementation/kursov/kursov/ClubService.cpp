#include "ClubService.h"
#include "Algorithm.h"
#include "Exceptions.h"
#include "Validation.h"
#include "Staff.h"
#include "FieldPlayer.h"
#include "GoalKeeper.h"
#include <fstream>
#include <iomanip>
#include <cstring>
#include <vector>
#include <ctime>
#include <cstdio>

static void throwFileOpenError(const char* fileName)                    // единое сообщение об ошибке файла
{
    char message[128] = {};
    sprintf_s(message, "Не удалось открыть файл %s", fileName);
    throw FileException(FILE_OPEN, message, fileName);
}

void logAction(const char* action)                                      // запись события в системный журнал
{
    std::ofstream logFile(LOG_FILE, std::ios::app);
    if (!logFile.is_open())
        return;                                                         // журнал не должен ломать работу программы

    time_t now = time(nullptr);
    tm localTime = {};
    localtime_s(&localTime, &now);                                      // локальные дата и время

    char stamp[32] = {};
    strftime(stamp, sizeof(stamp), "%d.%m.%Y %H:%M:%S", &localTime);

    logFile << "[" << stamp << "] " << action << "\n";
    logFile.close();
}

int getCurrentYear()                                                    // текущий год для проверки контрактов
{
    time_t now = time(nullptr);
    tm localTime = {};
    localtime_s(&localTime, &now);                                      // локальные дата и время
    return localTime.tm_year + 1900;                                    // год начиная с 1900
}

bool isContractExpiringThisYear(const char* contractEnd)                // проверка окончания контракта в текущем году
{
    if (contractEnd == nullptr)
        return false;

    char year[8] = {};
    sprintf_s(year, "%d", getCurrentYear());                            // текущий год в виде строки
    return strstr(contractEnd, year) != nullptr;                        // поиск года в дате контракта
}

void loadClubInfo(ClubInfo& club)                                       // чтение реквизитов клуба из файла
{
    std::ifstream inFile(CLUB_INFO_FILE);
    if (!inFile.is_open())
    {
        saveClubInfo(club);                                             // автосоздание файла по умолчанию
        return;
    }

    char line[256] = {};
    while (inFile.getline(line, sizeof(line)))                          // построчное чтение ключей
    {
        size_t length = strlen(line);
        if (length > 0 && line[length - 1] == '\r')
            line[length - 1] = '\0';
        if (line[0] == '\0' || line[0] == '#')
            continue;

        char* separator = strchr(line, '=');                            // разделитель ключ=значение
        if (separator == nullptr)
            continue;

        *separator = '\0';
        const char* key = line;
        const char* value = separator + 1;

        try
        {
            if (strcmp(key, "club_name") == 0)
            {
                validation::checkClubText(value, "club_name");
                strncpy_s(club.club_name, value, _TRUNCATE);
            }
            else if (strcmp(key, "foundation_year") == 0)
            {
                club.foundation_year = validation::parseInt(value, 1800, 2100, "foundation_year");
            }
            else if (strcmp(key, "stadium") == 0)
            {
                validation::checkClubText(value, "stadium");
                strncpy_s(club.stadium, value, _TRUNCATE);
            }
            else if (strcmp(key, "address") == 0)
            {
                validation::checkAddressText(value, "address");
                strncpy_s(club.address, value, _TRUNCATE);
            }
            else if (strcmp(key, "staff_count") == 0)
            {
                club.staff_count = validation::parseInt(value, 0, MAX_RECORDS, "staff_count");
            }
            else if (strcmp(key, "total_budget") == 0)
            {
                club.total_budget = validation::parseDouble(value, true, "total_budget");
            }
        }
        catch (const InputException& error)
        {
            throw FileException(FILE_FORMAT, error.what(), CLUB_INFO_FILE);
        }
    }

    inFile.close();
}

void saveClubInfo(const ClubInfo& club)                                 // сохранение реквизитов клуба
{
    std::ofstream outFile(CLUB_INFO_FILE, std::ios::trunc);
    if (!outFile.is_open())
        throwFileOpenError(CLUB_INFO_FILE);

    outFile << "club_name=" << club.club_name << "\n";
    outFile << "foundation_year=" << club.foundation_year << "\n";
    outFile << "stadium=" << club.stadium << "\n";
    outFile << "address=" << club.address << "\n";
    outFile << "staff_count=" << club.staff_count << "\n";
    outFile << "total_budget=" << std::fixed << std::setprecision(2) << club.total_budget << "\n";

    if (!outFile)
        throw FileException(FILE_WRITE, "Ошибка записи реквизитов клуба", CLUB_INFO_FILE);
    outFile.close();
}

FinanceStats collectFinanceStats(const Queue<Person*>& list)            // сбор финансовой статистики клуба
{
    FinanceStats stats = {};
    for (Person* person : list)                                         // обход всех записей очереди
    {
        if (person == nullptr)
            continue;

        stats.total_salary += person->getSalary();
        if (dynamic_cast<Staff*>(person) != nullptr)
            stats.staff_count++;                                        // сотрудник клуба
        else if (dynamic_cast<Player*>(person) != nullptr)
            stats.players_count++;                                      // игрок команды

        if (isContractExpiringThisYear(person->getContractEnd()))
            stats.expiring_contracts.push_back(person);                 // истекающий контракт
    }
    return stats;
}

void generateMatchSquad(const Queue<Person*>& list)                     // формирование заявки на матч
{
    std::ofstream outFile(MATCH_SQUAD_FILE);                            // открытие файла заявки
    if (!outFile.is_open())
        throwFileOpenError(MATCH_SQUAD_FILE);

    std::vector<Player*> squad = Algorithm::buildMatchSquad(list);      // единый отбор и сортировка состава

    outFile << std::left << std::setw(10) << "Статус" << std::setw(25) << "ФИО"
        << std::setw(10) << "Номер" << "Рейтинг" << "\n";

    int limit = static_cast<int>(squad.size());                         // состав уже ограничен лимитом
    for (int i = 0; i < limit; i++)                                     // запись лучших игроков в файл
    {
        const char* status = (i < MAX_STARTING_LINEUP) ? "Основа" : "Запас"; // первые игроки в основу, остальные в запас
        char fullName[FULL_NAME_LEN];                                   // буфер полного имени из Constants.h
        strcpy_s(fullName, squad[i]->getSurname());
        strcat_s(fullName, " ");
        strcat_s(fullName, squad[i]->getName());

        outFile << std::left << std::setw(10) << status
            << std::setw(25) << fullName
            << std::setw(10) << squad[i]->getNumber()
            << std::fixed << std::setprecision(2) << squad[i]->calculateRating() << "\n";
    }

    if (!outFile)
        throw FileException(FILE_WRITE, "Ошибка записи файла заявки на матч", MATCH_SQUAD_FILE);
    outFile.close();                                                    // закрытие файла
}

void generateFinanceReport(const Queue<Person*>& list, const ClubInfo& club) // формирование фин. отчета и контрактов
{
    std::ofstream outFile(FINANCE_REPORT_FILE);
    if (!outFile.is_open())
        throwFileOpenError(FINANCE_REPORT_FILE);

    FinanceStats stats = collectFinanceStats(list);                     // единый расчет финансовых показателей

    outFile << std::fixed << std::setprecision(2);                      // формат денежных сумм
    outFile << "=== ФИНАНСОВЫЙ ОТЧЕТ ФУТБОЛЬНОГО КЛУБА ===\n";
    outFile << "Название клуба: " << club.club_name << "\n";
    outFile << "Домашняя арена: " << club.stadium << "\n";
    outFile << "Общий годовой бюджет: " << club.total_budget << " BYN\n";
    outFile << "Суммарный фонд зарплат: " << stats.total_salary << " BYN\n";

    if (club.total_budget >= stats.total_salary)
        outFile << "Финансовый баланс: Профицит +" << (club.total_budget - stats.total_salary) << " BYN\n";
    else
        outFile << "Финансовый баланс: Дефицит " << (club.total_budget - stats.total_salary) << " BYN\n";

    outFile << "Численность персонала: " << stats.staff_count << "\n";
    outFile << "Численность футболистов: " << stats.players_count << "\n\n";

    outFile << "Сотрудники и игроки с истекающими контрактами (" << getCurrentYear() << " год):\n";
    for (Person* person : stats.expiring_contracts)                     // список истекающих контрактов
    {
        outFile << "- " << person->getSurname() << " " << person->getName()
            << " (Контракт до: " << person->getContractEnd() << ")\n";
    }

    if (!outFile)
        throw FileException(FILE_WRITE, "Ошибка записи финансового отчёта", FINANCE_REPORT_FILE);
    outFile.close();                                                    // закрытие файла отчета
}

void registerPlayer(Queue<Person*>& list, ClubInfo& club, Player* newPlayer, bool insertAtFront) // валидация и регистрация игрока
{
    if (newPlayer == nullptr)
        throw InputException(INPUT_NULL_ARGUMENT, "Передан пустой указатель на игрока", "player");

    double currentPayroll = 0.0;

    for (Person* person : list)                                         // проверка уникальности ID, номера и подсчет ФОТ
    {
        if (person->getId() == newPlayer->getId())
            throw InputException(INPUT_DUPLICATE_ID, "Сотрудник с таким ID уже существует", "id");

        if (Player* pl = dynamic_cast<Player*>(person))                 // проверка занятости номера среди игроков
        {
            if (pl->getNumber() == newPlayer->getNumber())
                throw InputException(INPUT_DUPLICATE_NUMBER, "Данный игровой номер уже занят", "number");
        }

        currentPayroll += person->getSalary();
    }

    if (currentPayroll + newPlayer->getSalary() > club.total_budget)    // контроль лимита бюджета клуба
        throw InputException(INPUT_BUDGET_EXCEEDED, "Превышен годовой бюджет клуба", "salary");

    if (insertAtFront)
        list.push_front(newPlayer);                                     // добавление в начало очереди
    else
        list.push_back(newPlayer);                                      // добавление в конец очереди
    club.staff_count = list.getCount();

    char message[128] = {};
    sprintf_s(message, "Добавлен игрок: %s (ID %d)", newPlayer->getSurname(), newPlayer->getId());
    logAction(message);                                                 // запись события с датой и временем
}

#include "ClubService.h"
#include "Exceptions.h"
#include "Staff.h"
#include "FieldPlayer.h"
#include "Goalkeeper.h"
#include <fstream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdio>

static void clearPartial(Queue<Person*>& list)                          // удаление частично загруженных записей
{
    for (Person* person : list)
    {
        delete person;                                                  // освобождение объектов
    }
    while (list.getBegin() != nullptr)
        list.pop_front();                                               // очистка узлов очереди
}

static bool compareByRating(const Player* first, const Player* second)  // сравнение игроков по рейтингу
{
    return first->calculateRating() > second->calculateRating();        // по убыванию полезности
}

static void throwFileOpenError(const char* fileName)                    // единое сообщение об ошибке файла
{
    char message[128] = {};
    sprintf_s(message, "Не удалось открыть файл %s", fileName);
    throw FileException(101, message);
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


class LineTokenizer                                                    // пошаговый разбор строки по разделителю
{
public:
    LineTokenizer(char* line, const char* fileName)                     // подготовка строки к разбору
    {
        this->context = nullptr;
        this->fileName = fileName;
        this->token = strtok_s(line, ";", &this->context);

        if (this->token == nullptr)                                     // пустая строка файла
        {
            char message[128] = {};
            sprintf_s(message, "Пустая строка в %s", fileName);
            throw FileException(102, message);
        }
    }

    const char* next()                                                  // следующее поле строки
    {
        if (this->token == nullptr)                                     // полей меньше, чем ожидалось
        {
            char message[128] = {};
            sprintf_s(message, "Не хватает полей в %s", this->fileName);
            throw FileException(102, message);
        }

        const char* value = this->token;
        this->token = strtok_s(nullptr, ";", &this->context);
        return value;
    }

    int nextInt()                                                       // целое поле
    {
        return atoi(this->next());
    }

    double nextDouble()                                                 // дробное поле
    {
        return atof(this->next());
    }

    void nextText(char* buffer, int bufferSize)                         // строковое поле в буфер
    {
        strncpy_s(buffer, bufferSize, this->next(), _TRUNCATE);
    }

private:
    char* context;
    const char* fileName;
    char* token;
};

struct PersonFields                                                     // общие поля сотрудника и игрока
{
    int person_id;
    char surname[STR_LEN];
    char name[STR_LEN];
    int age;
    double salary;
    char contract_end[STR_LEN];
};

static void readPersonFields(LineTokenizer& tokenizer, PersonFields& fields) // чтение общих полей
{
    fields.person_id = tokenizer.nextInt();
    tokenizer.nextText(fields.surname, STR_LEN);
    tokenizer.nextText(fields.name, STR_LEN);
    fields.age = tokenizer.nextInt();
    fields.salary = tokenizer.nextDouble();
    tokenizer.nextText(fields.contract_end, STR_LEN);
}

static void parseStaffLine(Queue<Person*>& list, char* line)            // разбор строки staff_init.txt
{
    LineTokenizer tokenizer(line, STAFF_INIT_FILE);
    PersonFields fields = {};
    readPersonFields(tokenizer, fields);

    const char* role = (strcmp(tokenizer.next(), ROLE_MANAGEMENT_TEXT) == 0) ? ROLE_MANAGEMENT_TEXT : ROLE_COACH_TEXT; // категория
    char title[STR_LEN] = {};
    tokenizer.nextText(title, STR_LEN);                                 // должность

    list.push_back(new Staff(fields.person_id, fields.surname, fields.name,
        fields.age, fields.salary, fields.contract_end, role, title));
}

static void parsePlayerLine(Queue<Person*>& list, char* line)           // разбор строки players_init.txt
{
    LineTokenizer tokenizer(line, PLAYERS_INIT_FILE);
    PersonFields fields = {};
    readPersonFields(tokenizer, fields);

    int number = tokenizer.nextInt();                                   // игровой номер
    int matches = tokenizer.nextInt();                                  // количество матчей
    bool isInjured = (tokenizer.nextInt() != 0);                        // статус здоровья
    bool isGoalkeeper = (strcmp(tokenizer.next(), ROLE_GOALKEEPER_TEXT) == 0); // тип игрока
    char position[STR_LEN] = {};
    tokenizer.nextText(position, STR_LEN);                              // амплуа
    int goals = tokenizer.nextInt();                                    // забитые мячи
    int assists = tokenizer.nextInt();                                  // голевые передачи
    int conceded = tokenizer.nextInt();                                 // пропущенные мячи
    int saves = tokenizer.nextInt();                                    // отраженные удары

    if (isGoalkeeper)
    {
        list.push_back(new Goalkeeper(fields.person_id, fields.surname, fields.name,
            fields.age, fields.salary, fields.contract_end,
            number, matches, isInjured, conceded, saves));
    }
    else
    {
        list.push_back(new FieldPlayer(fields.person_id, fields.surname, fields.name,
            fields.age, fields.salary, fields.contract_end,
            number, matches, isInjured, position, goals, assists));
    }
}

void loadClubInfo(ClubInfo& club)                                       // чтение реквизитов клуба из файла
{
    std::ifstream inFile(CLUB_INFO_FILE);
    if (!inFile.is_open())
    {
        saveClubInfo(club);                                             // автосоздание файла по умолчанию
        return;
    }

    char line[256];
    while (inFile.getline(line, sizeof(line)))                          // построчное чтение ключей
    {
        if (line[0] == '\0' || line[0] == '#')
            continue;

        char* separator = strchr(line, '=');                            // разделитель ключ=значение
        if (separator == nullptr)
            continue;

        *separator = '\0';
        const char* key = line;
        const char* value = separator + 1;

        if (strcmp(key, "club_name") == 0)
            strncpy_s(club.club_name, value, _TRUNCATE);
        else if (strcmp(key, "foundation_year") == 0)
            club.foundation_year = atoi(value);
        else if (strcmp(key, "stadium") == 0)
            strncpy_s(club.stadium, value, _TRUNCATE);
        else if (strcmp(key, "address") == 0)
            strncpy_s(club.address, value, _TRUNCATE);
        else if (strcmp(key, "staff_count") == 0)
            club.staff_count = atoi(value);
        else if (strcmp(key, "total_budget") == 0)
            club.total_budget = atof(value);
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

    outFile.close();
}

void loadFromInitText(Queue<Person*>& list)                             // загрузка состава из *_init.txt
{
    std::ifstream staffFile(STAFF_INIT_FILE);
    std::ifstream playersFile(PLAYERS_INIT_FILE);

    if (!staffFile.is_open() || !playersFile.is_open())                 // проверка наличия файлов
        throw FileException(101, "Не удалось открыть стартовые текстовые файлы");

    char line[512];
    try
    {
        while (staffFile.getline(line, sizeof(line)))                   // чтение сотрудников
        {
            if (line[0] != '\0')
                parseStaffLine(list, line);
        }

        while (playersFile.getline(line, sizeof(line)))                 // чтение игроков
        {
            if (line[0] != '\0')
                parsePlayerLine(list, line);
        }
    }
    catch (...)
    {
        clearPartial(list);                                             // откат при ошибке разбора
        throw;
    }

    staffFile.close();
    playersFile.close();
}

void loadFromBinary(Queue<Person*>& list)                               // загрузка состава из бинарных файлов
{
    std::ifstream staffFile(STAFF_BIN_FILE, std::ios::binary);
    std::ifstream playersFile(PLAYERS_BIN_FILE, std::ios::binary);

    if (!staffFile.is_open() || !playersFile.is_open())                 // проверка наличия базы
        throw FileException(101, "Бинарные файлы базы не найдены");

    try
    {
        StaffRecord staffRec = {};
        while (staffFile.read(reinterpret_cast<char*>(&staffRec), sizeof(StaffRecord)))
        {
            staffRec.surname[STR_LEN - 1] = '\0';                       // гарантия завершения строк
            staffRec.name[STR_LEN - 1] = '\0';
            staffRec.contract_end[STR_LEN - 1] = '\0';
            staffRec.title[STR_LEN - 1] = '\0';

            if (staffRec.person_id <= 0 || staffRec.surname[0] == '\0')
                throw FileException(103, "Повреждена запись в staff.bin");

            const char* role = (staffRec.role == ROLE_MANAGEMENT) ? ROLE_MANAGEMENT_TEXT : ROLE_COACH_TEXT;
            list.push_back(new Staff(staffRec.person_id, staffRec.surname, staffRec.name,
                staffRec.age, staffRec.salary, staffRec.contract_end, role, staffRec.title));
        }

        if (!staffFile.eof() || staffFile.gcount() != 0)                // неполная запись в конце файла
            throw FileException(103, "Ошибка чтения staff.bin");

        PlayerRecord playerRec = {};
        while (playersFile.read(reinterpret_cast<char*>(&playerRec), sizeof(PlayerRecord)))
        {
            playerRec.surname[STR_LEN - 1] = '\0';
            playerRec.name[STR_LEN - 1] = '\0';
            playerRec.contract_end[STR_LEN - 1] = '\0';
            playerRec.position[STR_LEN - 1] = '\0';

            if (playerRec.person_id <= 0 || playerRec.surname[0] == '\0')
                throw FileException(103, "Повреждена запись в players.bin");

            if (playerRec.role == ROLE_GOALKEEPER)
            {
                list.push_back(new Goalkeeper(playerRec.person_id, playerRec.surname, playerRec.name,
                    playerRec.age, playerRec.salary, playerRec.contract_end, playerRec.number,
                    playerRec.matches_played, playerRec.is_injured,
                    playerRec.conceded_goals, playerRec.saves));
            }
            else if (playerRec.role == ROLE_FIELD_PLAYER)
            {
                list.push_back(new FieldPlayer(playerRec.person_id, playerRec.surname, playerRec.name,
                    playerRec.age, playerRec.salary, playerRec.contract_end, playerRec.number,
                    playerRec.matches_played, playerRec.is_injured,
                    playerRec.position, playerRec.goals, playerRec.assists));
            }
            else
            {
                throw FileException(103, "Неизвестная роль игрока в players.bin");
            }
        }

        if (!playersFile.eof() || playersFile.gcount() != 0)            // неполная запись в конце файла
            throw FileException(103, "Ошибка чтения players.bin");
    }
    catch (...)
    {
        clearPartial(list);                                             // откат при ошибке загрузки
        throw;
    }

    staffFile.close();
    playersFile.close();
}

void saveToBinary(const Queue<Person*>& list)                           // сохранение базы в бинарные файлы
{
    std::ofstream fStaff(STAFF_BIN_FILE, std::ios::binary | std::ios::trunc);
    std::ofstream fPlayers(PLAYERS_BIN_FILE, std::ios::binary | std::ios::trunc);

    if (!fStaff.is_open() || !fPlayers.is_open())                       // проверка открытия обоих потоков
        throw FileException(101, "Ошибка открытия бинарных файлов!");

    for (Person* person : list)                                         // обход всей очереди персонала
    {
        if (Staff* st = dynamic_cast<Staff*>(person))                   // если сотрудник штаба
        {
            StaffRecord rec = {};                                       // упаковка данных в бинарную структуру
            rec.person_id = st->getId();
            strncpy_s(rec.surname, st->getSurname(), _TRUNCATE);
            strncpy_s(rec.name, st->getName(), _TRUNCATE);
            rec.age = st->getAge();
            rec.salary = st->getSalary();
            strncpy_s(rec.contract_end, st->getContractEnd(), _TRUNCATE);
            rec.role = (strcmp(st->getRole(), ROLE_MANAGEMENT_TEXT) == 0) ? ROLE_MANAGEMENT : ROLE_COACH;
            strncpy_s(rec.title, st->getTitle(), _TRUNCATE);

            fStaff.write(reinterpret_cast<char*>(&rec), sizeof(StaffRecord));
        }
        else if (Player* pl = dynamic_cast<Player*>(person))           // если футболист (полевой или вратарь)
        {
            PlayerRecord rec = {};                                      // упаковка общих полей игрока
            rec.person_id = pl->getId();
            strncpy_s(rec.surname, pl->getSurname(), _TRUNCATE);
            strncpy_s(rec.name, pl->getName(), _TRUNCATE);
            rec.age = pl->getAge();
            rec.salary = pl->getSalary();
            strncpy_s(rec.contract_end, pl->getContractEnd(), _TRUNCATE);
            rec.number = pl->getNumber();
            rec.matches_played = pl->getMatches();
            rec.is_injured = pl->getIsInjured();

            if (FieldPlayer* fp = dynamic_cast<FieldPlayer*>(pl))       // специфика полевого игрока
            {
                rec.role = ROLE_FIELD_PLAYER;
                strncpy_s(rec.position, fp->getPosition(), _TRUNCATE);
                rec.goals = fp->getGoals();
                rec.assists = fp->getAssists();
            }
            else if (Goalkeeper* gk = dynamic_cast<Goalkeeper*>(pl))    // специфика вратаря
            {
                rec.role = ROLE_GOALKEEPER;
                strncpy_s(rec.position, ROLE_GOALKEEPER_TEXT, _TRUNCATE);
                rec.conceded_goals = gk->getConcededGoals();
                rec.saves = gk->getSaves();
            }

            fPlayers.write(reinterpret_cast<char*>(&rec), sizeof(PlayerRecord));
        }
    }

    fStaff.close();                                                     // закрытие бинарных файлов
    fPlayers.close();
}

void saveToInitText(const Queue<Person*>& list)                         // сохранение базы в стартовые текстовые файлы
{
    std::ofstream staffFile(STAFF_INIT_FILE, std::ios::trunc);
    std::ofstream playersFile(PLAYERS_INIT_FILE, std::ios::trunc);

    if (!staffFile.is_open() || !playersFile.is_open())                 // проверка открытия обоих файлов
        throw FileException(101, "Ошибка открытия стартовых текстовых файлов!");

    for (Person* person : list)                                         // обход всей очереди персонала
    {
        if (person == nullptr)
            continue;

        if (Staff* st = dynamic_cast<Staff*>(person))                   // запись сотрудника в текстовый файл
        {
            staffFile << st->getId() << ';'
                << st->getSurname() << ';'
                << st->getName() << ';'
                << st->getAge() << ';'
                << std::fixed << std::setprecision(2) << st->getSalary() << ';'
                << st->getContractEnd() << ';'
                << st->getRole() << ';'
                << st->getTitle() << "\n";
        }
        else if (FieldPlayer* fp = dynamic_cast<FieldPlayer*>(person))  // запись полевого игрока в текстовый файл
        {
            playersFile << fp->getId() << ';'
                << fp->getSurname() << ';'
                << fp->getName() << ';'
                << fp->getAge() << ';'
                << std::fixed << std::setprecision(2) << fp->getSalary() << ';'
                << fp->getContractEnd() << ';'
                << fp->getNumber() << ';'
                << fp->getMatches() << ';'
                << (fp->getIsInjured() ? 1 : 0) << ';'
                << ROLE_FIELD_PLAYER_TEXT << ';'
                << fp->getPosition() << ';'
                << fp->getGoals() << ';'
                << fp->getAssists() << ";0;0\n";
        }
        else if (Goalkeeper* gk = dynamic_cast<Goalkeeper*>(person))    // запись вратаря в текстовый файл
        {
            playersFile << gk->getId() << ';'
                << gk->getSurname() << ';'
                << gk->getName() << ';'
                << gk->getAge() << ';'
                << std::fixed << std::setprecision(2) << gk->getSalary() << ';'
                << gk->getContractEnd() << ';'
                << gk->getNumber() << ';'
                << gk->getMatches() << ';'
                << (gk->getIsInjured() ? 1 : 0) << ';'
                << ROLE_GOALKEEPER_TEXT << ';'
                << ROLE_GOALKEEPER_TEXT << ";0;0;"
                << gk->getConcededGoals() << ';'
                << gk->getSaves() << "\n";
        }
    }

    staffFile.close();                                                  // закрытие текстовых файлов
    playersFile.close();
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

std::vector<Player*> buildMatchSquad(const Queue<Person*>& list)        // отбор здоровых игроков для заявки
{
    std::vector<Player*> squad;
    for (Person* person : list)
    {
        Player* pl = dynamic_cast<Player*>(person);
        if (pl != nullptr && !pl->getIsInjured())
            squad.push_back(pl);                                        // только доступные футболисты
    }

    std::sort(squad.begin(), squad.end(), compareByRating);             // сортировка по убыванию рейтинга
    if (squad.size() > static_cast<size_t>(MAX_SQUAD_SIZE))
        squad.resize(MAX_SQUAD_SIZE);                                   // ограничение размера заявки

    return squad;
}

void generateMatchSquad(const Queue<Person*>& list)                     // формирование заявки на матч
{
    std::ofstream outFile(MATCH_SQUAD_FILE);                           // открытие файла заявки
    if (!outFile.is_open())
        throwFileOpenError(MATCH_SQUAD_FILE);

    std::vector<Player*> squad = buildMatchSquad(list);                 // единый отбор и сортировка состава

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

    outFile.close();                                                    // закрытие файла отчета
}

void registerPlayer(Queue<Person*>& list, ClubInfo& club, Player* newPlayer) // валидация и регистрация игрока
{
    if (newPlayer == nullptr)
        throw InputException(1, "Передан пустой указатель на игрока!");

    if (newPlayer->getAge() < MIN_AGE || newPlayer->getAge() > MAX_AGE || // проверка возрастного ценза и номера
        newPlayer->getNumber() < MIN_NUMBER || newPlayer->getNumber() > MAX_NUMBER ||
        newPlayer->getSalary() <= 0)
    {
        throw InputException(2, "Некорректные данные возраста, номера или оклада!");
    }

    double currentPayroll = 0.0;

    for (Person* person : list)                                         // проверка уникальности ID, номера и подсчет ФОТ
    {
        if (person->getId() == newPlayer->getId())
            throw InputException(3, "Сотрудник с таким ID уже существует!");

        if (Player* pl = dynamic_cast<Player*>(person))                 // проверка занятости номера среди игроков
        {
            if (pl->getNumber() == newPlayer->getNumber())
                throw InputException(4, "Данный игровой номер уже занят!");
        }

        currentPayroll += person->getSalary();
    }

    if (currentPayroll + newPlayer->getSalary() > club.total_budget)    // контроль лимита бюджета клуба
        throw InputException(5, "Превышен годовой бюджет клуба!");

    list.push_back(newPlayer);                                          // добавление проверенного игрока в очередь
    club.staff_count++;

    char message[128] = {};
    sprintf_s(message, "Добавлен игрок: %s (ID %d)", newPlayer->getSurname(), newPlayer->getId());
    logAction(message);                                                 // запись события с датой и временем
}

#include "Menu.h"
#include "Input.h"
#include "ClubService.h"
#include "Exceptions.h"
#include "File.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdio>
#include <windows.h>

static void setColor(WORD color)                                       // установка цвета текста консоли
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

static const WORD COLOR_DEFAULT = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;         // обычный серый
static const WORD COLOR_HEADER  = FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY;   // яркий бирюзовый
static const WORD COLOR_LOGO    = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;    // яркий жёлтый
static const WORD COLOR_ERROR   = FOREGROUND_RED | FOREGROUND_INTENSITY;                       // яркий красный
static const WORD COLOR_OK      = FOREGROUND_GREEN | FOREGROUND_INTENSITY;                     // яркий зелёный

void showAppHeader()                                                   // вывод заголовка программы
{
    setColor(COLOR_LOGO);                                              // жёлтый ASCII-«мяч»
    std::cout << "\n        ,---.        ";
    setColor(COLOR_HEADER);
    std::cout << "ИС «Сведения об игроках футбольной команды»\n";
    setColor(COLOR_LOGO);
    std::cout << "       / .-. \\       ";
    setColor(COLOR_HEADER);
    std::cout << "Клуб: «Динамо-Минск», основан 1927\n";
    setColor(COLOR_LOGO);
    std::cout << "      | (   ) |      \n";
    std::cout << "       \\ '-' /       \n";
    std::cout << "        '---'        \n";
    setColor(COLOR_DEFAULT);
    std::cout << "=======================================================\n";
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


void clearClubList(Queue<Person*>& list)                               // освобождение памяти объектов и узлов очереди
{
    for (Person* person : list)
    {
        delete person;
    }
    while (list.getBegin() != nullptr)
        list.pop_front();                                               // удаление узлов без повторного удаления данных
}


void loadClubData(Queue<Person*>& list, ClubInfo& club)                 // выбор источника и загрузка состава
{
    FileTxt<Person*> staffTextFile(STAFF_INIT_FILE, STAFF_RECORDS);     // текстовая таблица сотрудников
    FileTxt<Person*> playersTextFile(PLAYERS_INIT_FILE, PLAYER_RECORDS); // текстовая таблица игроков
    FileBin<Person*> staffBinFile(STAFF_BIN_FILE, STAFF_RECORDS);       // бинарный файл сотрудников
    FileBin<Person*> playersBinFile(PLAYERS_BIN_FILE, PLAYER_RECORDS);  // бинарный файл игроков
    std::cout << "\nВыберите источник начальных данных:\n";
    std::cout << "1. Ввести с клавиатуры\n";
    std::cout << "2. Загрузить из текстовых файлов\n";
    std::cout << "3. Загрузить из бинарных файлов\n";
    int sourceChoice = readIntInRange("Ваш выбор", 1, 3);             // источник начальных данных

    bool isLoaded = false;
    if (sourceChoice == 2)
    {
        try
        {
            staffTextFile.load(list);                                   // загрузка сотрудников из staff_init.txt
            playersTextFile.load(list);                                 // загрузка игроков из players_init.txt
            isLoaded = true;
            setColor(COLOR_OK);
            std::cout << "Состав клуба загружен из текстовых файлов.\n";
            setColor(COLOR_DEFAULT);
            logAction("Загрузка состава из текстовых файлов");          // запись в журнал
        }
        catch (const Exception& textError)
        {
            clearClubList(list);                                        // очистка частичных данных
            setColor(COLOR_ERROR);
            std::cout << "Текстовые файлы недоступны (" << textError.what() << ").\n";
            setColor(COLOR_DEFAULT);
        }
    }
    else if (sourceChoice == 3)
    {
        try
        {
            staffBinFile.load(list);                                    // загрузка сотрудников из staff.bin
            playersBinFile.load(list);                                  // загрузка игроков из players.bin
            isLoaded = true;
            setColor(COLOR_OK);
            std::cout << "Состав клуба загружен из бинарных файлов.\n";
            setColor(COLOR_DEFAULT);
            logAction("Загрузка состава из бинарных файлов");           // запись события в журнал
        }
        catch (const Exception& binaryError)
        {
            clearClubList(list);                                        // очистка частичных данных
            setColor(COLOR_ERROR);
            std::cout << "Бинарные файлы недоступны (" << binaryError.what() << ").\n";
            setColor(COLOR_DEFAULT);
        }
    }

    if (!isLoaded)                                                      // ручной ввод при отсутствии данных
    {
        if (sourceChoice != 1)
        {
            setColor(COLOR_LOGO);
            std::cout << "Требуется ручное заполнение начального состава.\n";
            setColor(COLOR_DEFAULT);
        }
        fillClubList(list, club);
        logAction("Ручное заполнение состава");                         // запись события в журнал
    }
}


void runMainMenu(Queue<Person*>& list, ClubInfo& club, std::stack<UndoAction>& undoStack) // главный цикл меню
{
    int menuChoice = 0;
    do
    {
        setColor(COLOR_HEADER);
        std::cout << "\n---------------- ГЛАВНОЕ МЕНЮ ----------------\n";
        setColor(COLOR_DEFAULT);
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
        menuChoice = readIntInRange("Выберите действие", 0, 11);

        if (menuChoice == 1)
        {
            std::cout << "\nВыберите категорию для просмотра:\n";
            std::cout << "1. Все сотрудники и игроки\n";
            std::cout << "2. Руководство клуба\n";
            std::cout << "3. Тренерский штаб\n";
            std::cout << "4. Полевые игроки\n";
            std::cout << "5. Вратари команды\n";
            int catChoice = readIntInRange("Ваш выбор", 1, 5);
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
                setColor(COLOR_ERROR);
                std::cout << "Ошибка редактирования: " << editError.what() << "\n";
                setColor(COLOR_DEFAULT);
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
            sortRecords(list, undoStack);                                 // сортировка состава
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
                setColor(COLOR_OK);
                std::cout << "Заявка сохранена в match_squad.txt.\n";
                setColor(COLOR_DEFAULT);
                logAction("Формирование заявки в файл match_squad.txt");
            }
            catch (const Exception& reportError)
            {
                setColor(COLOR_ERROR);
                std::cout << "Ошибка формирования заявки: " << reportError.what() << "\n";
                setColor(COLOR_DEFAULT);
            }
        }
        else if (menuChoice == 11)
        {
            try
            {
                generateFinanceReport(list, club);                      // файл finance_report.txt
                setColor(COLOR_OK);
                std::cout << "Отчёт сохранён в finance_report.txt.\n";
                setColor(COLOR_DEFAULT);
                logAction("Формирование финансового отчёта в файл finance_report.txt");
            }
            catch (const Exception& reportError)
            {
                setColor(COLOR_ERROR);
                std::cout << "Ошибка формирования отчёта: " << reportError.what() << "\n";
                setColor(COLOR_DEFAULT);
            }
        }

    } while (menuChoice != 0);
}


void saveClubData(const Queue<Person*>& list, const ClubInfo& club)   // сохранение состава в выбранном формате
{
    FileTxt<Person*> staffTextFile(STAFF_INIT_FILE, STAFF_RECORDS);     // текстовая таблица сотрудников
    FileTxt<Person*> playersTextFile(PLAYERS_INIT_FILE, PLAYER_RECORDS); // текстовая таблица игроков
    FileBin<Person*> staffBinFile(STAFF_BIN_FILE, STAFF_RECORDS);       // бинарный файл сотрудников
    FileBin<Person*> playersBinFile(PLAYERS_BIN_FILE, PLAYER_RECORDS);  // бинарный файл игроков

    std::cout << "\nСохранить данные перед выходом?\n";
    std::cout << "1. В текстовые файлы\n";
    std::cout << "2. В бинарные файлы\n";
    std::cout << "3. В оба формата\n";
    std::cout << "0. Не сохранять\n";
    int saveChoice = readIntInRange("Ваш выбор", 0, 3);               // формат сохранения данных

    try
    {
        if (saveChoice == 1 || saveChoice == 3)
        {
            staffTextFile.save(list);                                   // сотрудники в staff_init.txt
            playersTextFile.save(list);                                 // игроки в players_init.txt
            setColor(COLOR_OK);
            std::cout << "Данные сохранены в текстовые файлы.\n";
            setColor(COLOR_DEFAULT);
            logAction("Сохранение базы клуба в текстовые файлы");
        }
        if (saveChoice == 2 || saveChoice == 3)
        {
            staffBinFile.save(list);                                    // сотрудники в staff.bin
            playersBinFile.save(list);                                  // игроки в players.bin
            setColor(COLOR_OK);
            std::cout << "Данные сохранены в бинарные файлы.\n";
            setColor(COLOR_DEFAULT);
            logAction("Сохранение базы клуба в бинарные файлы");
        }
        if (saveChoice != 0)
        {
            saveClubInfo(club);                                         // сохранение реквизитов
            logAction("Сохранение реквизитов клуба");                   // запись события в журнал
        }
    }
    catch (const Exception& saveError)
    {
        setColor(COLOR_ERROR);
        std::cout << "Ошибка сохранения данных: " << saveError.what() << "\n";
        setColor(COLOR_DEFAULT);
    }
}

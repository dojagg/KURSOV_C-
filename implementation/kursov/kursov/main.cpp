#include <iostream>
#include <clocale>
#include "Menu.h"
#include "ClubService.h"
#include "File.h"
#include <windows.h>

int main()
{
    SetConsoleCP(1251);                                                 // ввод с клавиатуры в CP1251
    SetConsoleOutputCP(1251);                                           // вывод в CP1251
    setlocale(LC_ALL, "Russian");
    char restartChoice = 'n';

    do
    {
        ClubInfo club;
        initDefaultClub(club);                                          // значения по умолчанию
        Queue<Person*> clubList;
        std::stack<UndoAction> undoStack;

        std::cout << "\n=======================================================\n";
        std::cout << "  ИС «Сведения об игроках футбольной команды»\n";
        std::cout << "=======================================================\n";

        try
        {
            loadClubInfo(club);                                         // чтение/автосоздание club_info.txt
        }
        catch (const std::exception& infoError)
        {
            std::cout << "Реквизиты клуба: используются значения по умолчанию ("
                << infoError.what() << ").\n";
        }

        FileTxt<Person*> textFile;                                      // хранилище текстовых файлов
        FileBin<Person*> binaryFile;                                    // хранилище бинарных файлов
        std::cout << "\nВыберите источник начальных данных:\n";
        std::cout << "1. Ввести с клавиатуры\n";
        std::cout << "2. Загрузить из текстового файла\n";
        std::cout << "3. Загрузить из бинарного файла\n";
        int sourceChoice = readIntInRange("Ваш выбор: ", 1, 3);         // источник начальных данных

        bool isLoaded = false;
        if (sourceChoice == 2)
        {
            try
            {
                textFile.load(clubList);                                // загрузка из *_init.txt
                isLoaded = true;
                std::cout << "Состав клуба загружен из стартовых текстовых файлов.\n";
                logAction("Загрузка состава из стартовых текстовых файлов"); // запись в журнал
            }
            catch (const std::exception& textError)
            {
                clearClubList(clubList);                                // очистка частичных данных
                while (clubList.getBegin() != nullptr)
                    clubList.pop_front();
                std::cout << "Текстовые файлы недоступны (" << textError.what() << ").\n";
            }
        }
        else if (sourceChoice == 3)
        {
            try
            {
                binaryFile.load(clubList);                              // загрузка из бинарных файлов
                isLoaded = true;
                std::cout << "Состав клуба загружен из бинарных файлов.\n";
                logAction("Загрузка состава из бинарных файлов");       // запись события в журнал
            }
            catch (const std::exception& binaryError)
            {
                clearClubList(clubList);                                // очистка частичных данных
                while (clubList.getBegin() != nullptr)
                    clubList.pop_front();
                std::cout << "Бинарные файлы недоступны (" << binaryError.what() << ").\n";
            }
        }

        if (!isLoaded)                                                  // ручной ввод при отсутствии данных
        {
            if (sourceChoice != 1)
                std::cout << "Требуется ручное заполнение начального состава.\n";
            fillClubList(clubList, club);
            logAction("Ручное заполнение состава");                     // запись события в журнал
        }

        club.staff_count = clubList.getCount();                         // актуализация численности
        showClubInfo(club);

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
                showByCategory(clubList, catChoice);
            }
            else if (menuChoice == 2)
            {
                addRecord(clubList, club, undoStack);
            }
            else if (menuChoice == 3)
            {
                editRecord(clubList, club, undoStack);
            }
            else if (menuChoice == 4)
            {
                deleteRecord(clubList, club, undoStack);
            }
            else if (menuChoice == 5)
            {
                undoLastOperation(clubList, club, undoStack);
            }
            else if (menuChoice == 6)
            {
                searchRecords(clubList);                                // поиск по параметрам
            }
            else if (menuChoice == 7)
            {
                sortRecords(clubList);                                  // сортировка состава
            }
            else if (menuChoice == 8)
            {
                showFinanceSummary(clubList, club);                     // финансовая сводка
            }
            else if (menuChoice == 9)
            {
                showMatchSquad(clubList);                               // заявка на матч
            }
            else if (menuChoice == 10)
            {
                try
                {
                    generateMatchSquad(clubList);                       // файл match_squad.txt
                    std::cout << "Заявка сохранена в match_squad.txt.\n";
                    logAction("Формирование заявки в файл match_squad.txt");
                }
                catch (const std::exception& reportError)
                {
                    std::cout << "Ошибка формирования заявки: " << reportError.what() << "\n";
                }
            }
            else if (menuChoice == 11)
            {
                try
                {
                    generateFinanceReport(clubList, club);              // файл finance_report.txt
                    std::cout << "Отчёт сохранён в finance_report.txt.\n";
                    logAction("Формирование финансового отчёта в файл finance_report.txt");
                }
                catch (const std::exception& reportError)
                {
                    std::cout << "Ошибка формирования отчёта: " << reportError.what() << "\n";
                }
            }

        } while (menuChoice != 0);

        std::cout << "\nСохранить данные перед выходом?\n";
        std::cout << "1. В текстовый файл\n";
        std::cout << "2. В бинарный файл\n";
        std::cout << "3. В оба формата\n";
        std::cout << "0. Не сохранять\n";
        int saveChoice = readIntInRange("Ваш выбор: ", 0, 3);           // формат сохранения данных

        try
        {
            if (saveChoice == 1 || saveChoice == 3)
            {
                textFile.save(clubList);                                // сохранение в стартовые текстовые файлы
                std::cout << "Данные сохранены в текстовые файлы.\n";
                logAction("Сохранение базы клуба в текстовые файлы");
            }
            if (saveChoice == 2 || saveChoice == 3)
            {
                binaryFile.save(clubList);                              // сохранение в бинарные файлы
                std::cout << "Данные сохранены в бинарные файлы.\n";
                logAction("Сохранение базы клуба в бинарные файлы");
            }
            if (saveChoice != 0)
            {
                saveClubInfo(club);                                     // сохранение реквизитов
                logAction("Сохранение реквизитов клуба");               // запись события в журнал
            }
        }
        catch (const std::exception& saveError)
        {
            std::cout << "Ошибка сохранения данных: " << saveError.what() << "\n";
        }

        clearUndoStack(undoStack);
        clearClubList(clubList);

        std::cout << "\nПерезапустить программу? (y/n): ";
        std::cin >> restartChoice;
        clearInputStream();

    } while (restartChoice == 'y' || restartChoice == 'Y');

    std::cout << "\nРабота программы успешно завершена.\n";
    return 0;
}

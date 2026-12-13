#include <iostream>
#include <clocale>
#include "Menu.h"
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
        initDefaultClub(club);
        Queue<Person*> clubList;
        Stack<UndoAction> undoStack;

        std::cout << "\n=======================================================\n";
        std::cout << "  ИС «Сведения об игроках футбольной команды»\n";
        std::cout << "=======================================================\n";
        showClubInfo(club);

        std::cout << "Выберите режим начального заполнения:\n";
        std::cout << "1. Ручной ввод с клавиатуры\n";
        std::cout << "2. Демонстрационное автозаполнение (8 персон)\n";
        int fillMode = readIntInRange("Ваш выбор: ", 1, 2);

        fillClubList(clubList, club, fillMode);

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
            std::cout << "0. Выход\n";
            menuChoice = readIntInRange("Выберите действие: ", 0, 9);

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

        } while (menuChoice != 0);

        clearUndoStack(undoStack);
        clearClubList(clubList);

        std::cout << "\nПерезапустить программу? (y/n): ";
        std::cin >> restartChoice;
        clearInputStream();

    } while (restartChoice == 'y' || restartChoice == 'Y');

    std::cout << "\nРабота программы успешно завершена.\n";
    return 0;
}

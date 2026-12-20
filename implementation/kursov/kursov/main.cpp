#include <iostream>
#include <clocale>
#include <windows.h>
#include "Menu.h"
#include "ClubService.h"
#include "Exceptions.h"

int main()
{
    SetConsoleCP(1251);                                                 // ввод с клавиатуры в CP1251
    SetConsoleOutputCP(1251);                                           // вывод в CP1251
    setlocale(LC_ALL, "Russian");
    int restartChoice = 0;

    do
    {
        ClubInfo club;
        initDefaultClub(club);                                          // значения по умолчанию
        Queue<Person*> clubList;
        std::stack<UndoAction> undoStack;

        showAppHeader();                                                // заголовок программы

        try
        {
            loadClubInfo(club);                                         // чтение/автосоздание club_info.txt
        }
        catch (const Exception& infoError)
        {
            std::cout << "Реквизиты клуба: используются значения по умолчанию ("
                << infoError.what() << ").\n";
        }

        loadClubData(clubList, club);                                   // выбор источника и загрузка состава
        club.staff_count = clubList.getCount();                         // актуализация численности
        showClubInfo(club);
        runMainMenu(clubList, club, undoStack);                         // основной цикл меню
        saveClubData(clubList, club);                                   // сохранение в выбранном формате

        clearUndoStack(undoStack);
        clearClubList(clubList);

        restartChoice = readIntInRange("Перезапустить программу? (1 - да, 0 - нет): ", 0, 1);

    } while (restartChoice == 1);

    std::cout << "\nРабота программы успешно завершена.\n";
    return 0;
}

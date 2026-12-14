# AGENTS.md

## Область работы (Scope)
- Реализуем курсовую работу **по `PLAN.md`**: этап I (ООП-иерархия, двунаправленная очередь `Queue<T>`, стек отмены `Stack<T>`, поиск/сортировка/консольные сводки) и этап II (исключения, файловый ввод-вывод, `ClubService`, текстовые отчёты, `logs.txt`, вспомогательный STL) — на базе архитектуры из `TYPST/report.pdf` (`TYPST/report.typ`), текущего кода в `implementation/kursov/kursov/` и паттернов меню/очереди из `.refs/lab4/`.
- **Текущая согласованная архитектура контейнеров:** основная двунаправленная очередь — собственная `Queue<T>` с итератором `QueueIterator<T>`; стек отмены — стандартный `std::stack<UndoAction>` из STL (как указано в пояснительной записке); вспомогательный STL разрешён для сервисных задач (`std::vector`, `std::sort`).
- **Исключения:** собственная иерархия `InputException`, `FileException`, `ContainerException` от `std::exception` (без общего `AppException`); стандартные `std::runtime_error`/`std::invalid_argument` в новом коде не использовать.
- Папку `TYPST/` (и `.refs/`) **не редактировать** без прямого указания пользователя.

## Структура и текущая база кода
- Решение Visual Studio 2022 (`v143`, `Unicode`, консольное приложение): `implementation/kursov/kursov.sln`, проект `implementation/kursov/kursov/kursov.vcxproj`.
- Референсные лабы: `.refs/lab3/` (иерархия наследования + массив указателей + `Menu`) и `.refs/lab4/` (шаблонный `Queue.h`, шаблонный `Menu.h`, цикл `main.cpp` с `setlocale(LC_ALL, "Russian")`).
- Текущие файлы в `implementation/kursov/kursov/`:
  - `Constants.h` — `STR_LEN` (32), `FULL_NAME_LEN` (64), `MIN_AGE`/`MAX_AGE`, `MIN_NUMBER`/`MAX_NUMBER`, лимиты и имена файлов, тексты ролей, `enum PersonRole`, структуры `ClubInfo`, `StaffRecord`, `PlayerRecord`.
  - Иерархия классов (3 уровня): `Person` (`Person.h/.cpp`) -> `Staff` (`Staff.h/.cpp`) и абстрактный `Player` (`Player.h/.cpp`, `calculateRating() const = 0`) -> `FieldPlayer` (`FieldPlayer.h/.cpp`), `Goalkeeper` (`GoalKeeper.h/.cpp`).
  - **Нюанс регистра**: файл вратаря называется `GoalKeeper.h`/`GoalKeeper.cpp` (с заглавной `K`), а класс внутри — `Goalkeeper` (со строчной `k`); в коде подключается `#include "Goalkeeper.h"`.
  - `Queue.h` — шаблонная очередь `struct Queue<T>` (узел `struct item<T>`, итератор `QueueIterator<T>`): `push_back`, `push_front`, `pop_front`, `pop_back`, `find`, `remove`, `detach`, `attachAt`, `begin`, `end`, `getCount`, `getBegin`, `getEnd`. Деструктор `~Queue()` удаляет только узлы `item<T>`, поэтому при хранении `Person*` (или `T*`) объекты нужно освобождать отдельно.
  - `Exceptions.h`/`Exceptions.cpp` — `InputException`, `FileException`, `ContainerException` с кодом и буфером сообщения.
  - `Menu.h`/`Menu.cpp` — валидация ввода, заполнение, просмотр, CRUD, Undo (`std::stack`), поиск, сортировка, консольные сводки и журналирование; `ClubService.h/.cpp` — файловое хранение, отчёты, исключения, демо-данные и вспомогательный STL; `main.cpp` — меню, загрузка/сохранение базы.
  - **Текущий статус:** шаги 1–6 `PLAN.md` выполнены; проведён рефакторинг (STL-стек, итератор очереди, иерархия исключений, вынос констант и демо-данных, динамический год контрактов, `Goalkeeper` как `class`); сборка 0/0, сценарии проверены. Далее — финальная сверка с запиской и живая проверка в Visual Studio.

## Кодстайл (по `.refs/lab3`, `.refs/lab4` и `implementation/kursov/kursov/`)
- **Заголовки и пространства имён**: `#pragma once`; без `using namespace std;` (везде явный префикс `std::`).
- **Уровень C++ и типы**: базовый ООП C++ без фич C++17/20, умных указателей, лямбд и оверинжиниринга. Строки — фиксированные `char[STR_LEN]` / `const char*`, без `std::string`; работа со строками через `<cstring>` и безопасные MSVC-функции (`strncpy_s`, `strcpy_s`, `strcat_s`, `strcmp`).
- **Именование**:
  - классы и структуры данных — `PascalCase` (`Person`, `FieldPlayer`, `Queue`, `ClubInfo`), кроме `struct item` в `Queue.h`;
  - поля классов и методы — `camelCase` (`contractEnd`, `isInjured`, `concededGoals`, `getContractEnd`, `calculateRating`, `printInfo`, `getCount`, `getBegin`);
  - поля структур из `Constants.h` — `snake_case` (`club_name`, `person_id`, `matches_played`);
  - константы и значения `enum` — `ALL_CAPS` (`STR_LEN`, `ROLE_MANAGEMENT`).
- **Скобки и форматирование**:
  - скобки в стиле Allman (`{` и `}` на новых строках) для классов, функций, циклов, `if`/`else`; отступ 4 пробела;
  - однострочные ветки `if`/`else`/`while` допускаются без фигурных скобок;
  - пустые деструкторы в `.cpp` пишутся в одну строку: `Person::~Person() {}`;
  - в методах используется явный `this->` для полей и вызовов методов объекта;
  - конструктор по умолчанию инициализирует поля в теле (`: Person()`), параметризованный передаёт параметры базе через список инициализации, а свои поля задаёт в теле;
  - полиморфизм и `const`: `virtual ~Base()`, `override` у переопределённых методов, `const` на геттерах и методах чтения;
  - консольный табличный вывод — через `<iomanip>` (`std::left`, `std::setw`, `std::fixed`, `std::setprecision(2)`), в `main()` — `setlocale(LC_ALL, "Russian");`.
- **Комментарии**:
  - краткие однострочные `//` на русском языке, выровненные справа от строки (примерно на 65–73 колонке), поясняющие суть класса, поля, метода или шага;
  - без Doxygen/Javadoc (`/** ... */`, `@param`, `@return`), без многословных ИИ-докстрингов.

## Кодировка и Visual Studio
- **Кодировка исходников**: все `.h` и `.cpp` файлы в `implementation/kursov/kursov/` сохранять в **Windows-1251 (CP1251)** без BOM (в `kursov.vcxproj` нет `/utf-8`, а вывод в консоль настроен под `setlocale(LC_ALL, "Russian")`).
- **Добавление файлов в проект**: при создании любых новых `.cpp` или `.h` файлов обязательно вносить их в `kursov.vcxproj` и `kursov.vcxproj.filters` и **явно сообщать пользователю** о добавлении, чтобы он проверил регистрацию в Visual Studio.

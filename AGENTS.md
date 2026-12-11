# AGENTS.md

## Область работы (Scope)
- Реализуем курсовую работу **строго до этапа с двунаправленной очередью включительно** — на базе архитектуры из `TYPST/report.pdf` (`TYPST/report.typ`), текущего кода в `implementation/kursov/kursov/` и паттернов меню/очереди из `.refs/lab4/`.
- **Запрещено**:
  - использовать стандартные контейнеры STL (`std::vector`, `std::list`, `std::queue`, `std::map` и т.д.) и `<algorithm>` — используется только собственный шаблон `Queue<T>` и C-массивы/`char[]`;
  - использовать файловый ввод-вывод (`<fstream>`, `ifstream`, `ofstream`, сохранение в `.bin`/`.txt`, `logs.txt`);
  - реализовывать функционал следующих этапов курсовой, которые идут после очереди.
- `ClubService.h` и `ClubService.cpp` уже есть в `implementation/kursov/kursov/` и содержат `<fstream>` — **оставлять их нетронутыми и не вызывать** в новом коде.
- Папку `TYPST/` (и `.refs/`) **не редактировать** без прямого указания пользователя.

## Структура и текущая база кода
- Решение Visual Studio 2022 (`v143`, `Unicode`, консольное приложение): `implementation/kursov/kursov.sln`, проект `implementation/kursov/kursov/kursov.vcxproj`.
- Референсные лабы: `.refs/lab3/` (иерархия наследования + массив указателей + `Menu`) и `.refs/lab4/` (шаблонный `Queue.h`, шаблонный `Menu.h`, цикл `main.cpp` с `setlocale(LC_ALL, "Russian")`).
- Текущие файлы в `implementation/kursov/kursov/`:
  - `Constants.h` — `STR_LEN` (32), `FULL_NAME_LEN` (64), `MIN_AGE`/`MAX_AGE`, `MIN_NUMBER`/`MAX_NUMBER`, `enum PersonRole`, структуры `ClubInfo`, `StaffRecord`, `PlayerRecord`.
  - Иерархия классов (3 уровня): `Person` (`Person.h/.cpp`) -> `Staff` (`Staff.h/.cpp`) и абстрактный `Player` (`Player.h/.cpp`, `calculateRating() const = 0`) -> `FieldPlayer` (`FieldPlayer.h/.cpp`), `Goalkeeper` (`GoalKeeper.h/.cpp`).
  - **Нюанс регистра**: файл вратаря называется `GoalKeeper.h`/`GoalKeeper.cpp` (с заглавной `K`), а класс внутри — `Goalkeeper` (со строчной `k`); в коде подключается `#include "Goalkeeper.h"`.
  - `Queue.h` — шаблонный узел `item<T>` и двунаправленная очередь `Queue<T>` (`push_back`, `push_front`, `pop_front`, `pop_back`, `find`, `remove`, `getCount`, `getBegin`). Деструктор `~Queue()` удаляет только узлы `item<T>`, поэтому при хранении `Person*` (или `T*`) объекты нужно освобождать отдельно (как `clearCatalog` в `.refs/lab4/Menu.h`).
  - `main.cpp` и `Menu.h`/`.cpp` пока не созданы.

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
- **Добавление файлов в проект**: при создании любых новых `.cpp` или `.h` файлов обязательно явно сообщать пользователю, чтобы он добавил их в `kursov.vcxproj` (и `.vcxproj.filters`) в Visual Studio.

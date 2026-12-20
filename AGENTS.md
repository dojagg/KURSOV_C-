# AGENTS.md

## Область работы (Scope)
- Реализуем курсовую работу **по `PLAN.md`** и требованиям лабораторных 3–8 непосредственно в проекте `implementation/kursov/kursov/`: ООП-иерархия, двунаправленная очередь `Queue<T>`, стек отмены `std::stack<UndoAction>`, исключения, валидация, универсальные файлы, поиск/сортировка, отчёты `logs.txt`/`match_squad.txt`/`finance_report.txt`. Ориентир по структуре — `TYPST/виталик_listing.pdf`, паттерны меню/очереди — `.refs/lab4/`; несопоставимые C++20/Qt-решения не копировать.
- **Согласованная архитектура контейнеров:** основная двунаправленная очередь — собственная `Queue<T>` с итератором `QueueIterator<T>`; алгоритмы вынесены в отдельный класс `Algorithm`; стек отмены — `std::stack<UndoAction>`. Вспомогательный STL ограничен текущими задачами (`std::vector`, `std::sort`, `std::stack`); новые STL-контейнеры без необходимости не вводить.
- **Исключения:** собственный базовый `Exception : std::exception` (код `errorCode`, буфер `message[80]`) и наследники `InputException` (+ `field[32]`), `FileException` (+ `fileName[260]`), `ContainerException` (+ `index`). Коды: ввод 1–100, файлы 101–200, контейнер 201–300. Модель/валидация бросают `InputException`, меню ловит и повторяет ввод; стандартные `std::runtime_error`/`std::invalid_argument` в новом коде не использовать.
- Папку `TYPST/` (и `.refs/`) **не редактировать** без прямого указания пользователя.

## Структура и текущая база кода
- Решение Visual Studio 2022 (`v143`, `Unicode`, консольное приложение): `implementation/kursov/kursov.sln`, проект `implementation/kursov/kursov/kursov.vcxproj`.
- Референсные лабы: `.refs/lab3/` (иерархия наследования + массив указателей + `Menu`) и `.refs/lab4/` (шаблонный `Queue.h`, шаблонный `Menu.h`, цикл `main.cpp` с `setlocale(LC_ALL, "Russian")`).
- Текущие файлы в `implementation/kursov/kursov/`:
  - `Constants.h` — `STR_LEN` (32), `FULL_NAME_LEN` (64), `FILE_PATH_LEN` (260), лимиты, `CLUB_INFO_FILE`, `CLUB_INIT_FILE` (`club_init.txt`), `CLUB_BIN_FILE` (`club_data.bin`), `LOG_FILE`, `MATCH_SQUAD_FILE`, `FINANCE_REPORT_FILE`, тексты ролей, `enum PersonRole`, структуры `ClubInfo`, `StaffRecord`, `PlayerRecord`.
  - Иерархия классов (3 уровня): `Person` (`Person.h/.cpp`) -> `Staff` (`Staff.h/.cpp`) и абстрактный `Player` (`Player.h/.cpp`, `calculateRating() const = 0`) -> `FieldPlayer` (`FieldPlayer.h/.cpp`), `Goalkeeper` (`GoalKeeper.h/.cpp`). В `Person.h/.cpp` также собраны friend-операторы потокового ввода-вывода всей иерархии, текстовый парсинг записей и специализация `BinaryIO<Person*>`.
  - **Нюанс регистра**: файл вратаря называется `GoalKeeper.h`/`GoalKeeper.cpp` (с заглавной `K`), а класс внутри — `Goalkeeper` (со строчной `k`); в коде подключается `#include "GoalKeeper.h"`.
  - `Queue.h`/`Queue.cpp` — шаблонная очередь `struct Queue<T>` (узел `struct item<T>`, итератор `QueueIterator<T>`): `push_back`, `push_front`, `pop_front`, `pop_back`, `find`, `remove`, `detach`, `attachAt`, `begin`, `end`, `getCount`, `getBegin`, `getEnd`. Деструктор `~Queue()` удаляет только узлы `item<T>`, поэтому при хранении `Person*` (или `T*`) объекты освобождаются отдельно (см. `clearClubList`).
  - `Exceptions.h/.cpp` — `ErrorCode`, базовый `Exception`, наследники `InputException`, `FileException`, `ContainerException`.
  - `Validation.h/.cpp` — `TextValidator` и `namespace validation`: проверки ID/возраста/оклада/диапазонов, строк по смыслу поля (ФИО/амплуа, должности с `(PRO)/(A)/(B)`, адрес), ролей, дат `ДД.ММ.ГГГГ` (1900–2100), разбор чисел `parseInt`/`parseDouble` без `atoi/atof`.
  - `Input.h/.cpp` — построчный ввод через `std::cin.getline`: `readLine`, `readIntInRange`, `readIntWithBounds`, `readPositiveDouble`, `readNonEmptyString`, `readValidatedString`; при ошибке валидации меню повторяет ввод.
  - `File.h/.cpp` — `FileBase`, шаблонный интерфейс `File<T>`, `FileTxt<T>` (через `operator<<`/`operator>>`), `FileBin<T>` (через `BinaryIO<T>`), специализация `BinaryIO<Person*>`; ошибки оборачиваются в `FileException`. Текстовый формат `club_init.txt`: `;`-поля с тегами `P/S/F/G/PL`; бинарный — `club_data.bin` с тегами `P/S/F/G` и POD-структурами `StaffRecord`/`PlayerRecord`.
  - `Algorithm.h/.cpp` — `Algorithm::findAll<Base,Target,Predicate>`, `Algorithm::sortQueue<T,Compare>` (через `std::vector`/`std::sort` и пересборку `Queue`), `Algorithm::buildMatchSquad` (здоровые игроки, сортировка по рейтингу, лимит `MAX_SQUAD_SIZE`).
  - `Menu.h/.cpp` — валидированный ввод, заполнение, просмотр, CRUD, Undo (`std::stack`), поиск/сортировка через `Algorithm`, консольные сводки, очистка `Queue`, а также запуск сценария (`loadClubData`, `runMainMenu`, `saveClubData`); `ClubService.h/.cpp` — реквизиты клуба, журнал, финансовые показатели, отчёты, `registerPlayer`; `main.cpp` — минимальная точка входа: настройка консоли, цикл перезапуска и вызовы `Menu`/`ClubService`.
  - **Текущий статус:** требования лабораторных 3–8 по согласованным решениям реализованы; сборка Debug x64 MSBuild — 0 ошибок/предупреждений; проверены загрузка текста/бинарника, валидация, поиск, все сортировки, заявка/отчёты, добавление в начало/конец, редактирование, удаление, Undo и round-trip сохранение. `TYPST/` и пояснительная записка не обновлялись.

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

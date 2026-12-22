#pragma once

const int STR_LEN = 32;                                                 // максимальная длина строковых полей
const int FULL_NAME_LEN = 64;                                           // длина полного имени для отчетов
const int MIN_AGE = 16;                                                 // минимальный возраст спортсмена
const int MAX_AGE = 75;                                                 // максимальный возраст персонала
const int MIN_NUMBER = 1;                                               // минимальный игровой номер
const int MAX_NUMBER = 99;                                              // максимальный игровой номер
const int MAX_ID = 9999;                                                // максимальный уникальный идентификатор
const int MAX_RECORDS = 100;                                            // максимальное количество записей в очереди
const int MAX_INITIAL_INPUT = 50;                                       // максимальное количество персон при ручном вводе
const int MAX_SQUAD_SIZE = 18;                                          // максимальное количество игроков в заявке
const int MAX_STARTING_LINEUP = 11;                                     // количество игроков в основном составе
const int MAX_MATCHES = 2000;                                           // максимальное количество матчей
const int MAX_GOALS = 1000;                                             // максимальное количество забитых мячей
const int MAX_ASSISTS = 1000;                                           // максимальное количество голевых передач
const int MAX_CONCEDED = 1000;                                          // максимальное количество пропущенных мячей
const int MAX_SAVES = 5000;                                             // максимальное количество отраженных ударов

const int FILE_PATH_LEN = 260;                                          // максимальная длина пути к файлу
const char CLUB_INFO_FILE[] = "club_info.txt";                          // файл реквизитов клуба
const char STAFF_INIT_FILE[] = "staff_init.txt";                         // текстовая таблица сотрудников клуба
const char PLAYERS_INIT_FILE[] = "players_init.txt";                     // текстовая таблица игроков команды
const char STAFF_BIN_FILE[] = "staff.bin";                               // бинарный файл сотрудников клуба
const char PLAYERS_BIN_FILE[] = "players.bin";                           // бинарный файл игроков команды
const char LOG_FILE[] = "logs.txt";                                     // файл системного журнала
const char MATCH_SQUAD_FILE[] = "match_squad.txt";                      // файл заявки на матч
const char FINANCE_REPORT_FILE[] = "finance_report.txt";                // файл финансового отчета

const char DEFAULT_CLUB_NAME[] = "Динамо-Минск";                        // название клуба по умолчанию
const int DEFAULT_FOUNDATION_YEAR = 1927;                               // год основания клуба по умолчанию
const char DEFAULT_STADIUM[] = "Динамо";                                // домашняя арена по умолчанию
const char DEFAULT_ADDRESS[] = "г. Минск, ул. Кирова 8";                // адрес штаба по умолчанию
const double DEFAULT_TOTAL_BUDGET = 5500000.00;                         // годовой бюджет по умолчанию

const char ROLE_MANAGEMENT_TEXT[] = "Руководство";                      // текстовая метка руководства
const char ROLE_COACH_TEXT[] = "Тренер";                                // текстовая метка тренера
const char ROLE_GOALKEEPER_TEXT[] = "Вратарь";                          // текстовая метка вратаря
const char ROLE_FIELD_PLAYER_TEXT[] = "Полевой";                        // текстовая метка полевого игрока

enum PersonRole                                                         // категория персонала и игроков
{
	ROLE_MANAGEMENT = 1,                                                // руководство клуба
	ROLE_COACH,                                                         // тренерский штаб
	ROLE_GOALKEEPER,                                                    // вратарь команды
	ROLE_FIELD_PLAYER                                                   // полевой игрок
};

//  хранение реквизитов клуба без поведения
struct ClubInfo                                                         // сведения о футбольном клубе
{
	char club_name[STR_LEN];                                            // название клуба
	int foundation_year;                                                // год основания
	char stadium[STR_LEN];                                              // домашняя арена
	char address[FULL_NAME_LEN];                                        // адрес штаб-квартиры
	int staff_count;                                                    // общая численность состава (сотрудники + игроки)
	double total_budget;                                                // общий бюджет клуба
};

//  только поля данных сотрудника
struct StaffRecord                                                      // структура бинарной записи сотрудника
{
	int person_id;                                                      // уникальный номер сотрудника
	char surname[STR_LEN];                                              // фамилия сотрудника
	char name[STR_LEN];                                                 // имя сотрудника
	int age;                                                            // возраст сотрудника
	double salary;                                                      // заработная плата
	char contract_end[STR_LEN];                                         // дата окончания контракта
	PersonRole role;                                                    // категория (Руководство/Тренер)
	char title[STR_LEN];                                                // должность или лицензия
};

// только поля данных игрока
struct PlayerRecord                                                     // структура бинарной записи футболиста
{
	int person_id;                                                      // уникальный номер игрока
	char surname[STR_LEN];                                              // фамилия игрока
	char name[STR_LEN];                                                 // имя игрока
	int age;                                                            // возраст футболиста
	double salary;                                                      // заработная плата
	char contract_end[STR_LEN];                                         // дата окончания контракта
	int number;                                                         // игровой номер на футболке
	PersonRole role;                                                    // амплуа (Вратарь/Полевой)
	int matches_played;                                                 // количество сыгранных матчей
	int goals;                                                          // забитые мячи (0 для вратарей)
	int assists;                                                        // голевые передачи (0 для вратарей)
	int conceded_goals;                                                 // пропущенные мячи (0 для полевых)
	int saves;                                                          // отраженные удары (0 для полевых)
	bool is_injured;                                                    // статус здоровья игрока
	char position[STR_LEN];                                             // амплуа полевого игрока
};

// цвета консоли (значения = флаги FOREGROUND_*: BLUE=1, GREEN=2, RED=4, INTENSITY=8)
const unsigned short COLOR_DEFAULT = 0x0007;                             // обычный серый
const unsigned short COLOR_HEADER  = 0x000B;                             // яркий бирюзовый
const unsigned short COLOR_LOGO    = 0x000E;                             // яркий жёлтый
const unsigned short COLOR_ERROR   = 0x000C;                             // яркий красный
const unsigned short COLOR_OK      = 0x000A;                             // яркий зелёный
void setColor(unsigned short color);                                     // установка цвета текста консоли (определение в Menu.cpp)

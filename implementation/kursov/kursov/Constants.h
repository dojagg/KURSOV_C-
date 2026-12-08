#pragma once

const int STR_LEN = 32;                                                 // максимальна€ длина строковых полей
const int FULL_NAME_LEN = 64;                                           // длина полного имени дл€ отчетов
const int MIN_AGE = 16;                                                 // минимальный возраст спортсмена
const int MAX_AGE = 75;                                                 // максимальный возраст персонала
const int MIN_NUMBER = 1;                                               // минимальный игровой номер
const int MAX_NUMBER = 99;                                              // максимальный игровой номер

enum PersonRole                                                         // категори€ персонала и игроков
{
	ROLE_MANAGEMENT = 1,                                                // руководство клуба
	ROLE_COACH,                                                         // тренерский штаб
	ROLE_GOALKEEPER,                                                    // вратарь команды
	ROLE_FIELD_PLAYER                                                   // полевой игрок
};

struct ClubInfo                                                         // сведени€ о футбольном клубе
{
	char club_name[STR_LEN];                                            // название клуба
	int foundation_year;                                                // год основани€
	char stadium[STR_LEN];                                              // домашн€€ арена
	char address[FULL_NAME_LEN];                                        // адрес штаб-квартиры
	int staff_count;                                                    // численность персонала
	double total_budget;                                                // общий бюджет клуба
};

struct StaffRecord                                                      // структура бинарной записи сотрудника
{
	int person_id;                                                      // уникальный номер сотрудника
	char surname[STR_LEN];                                              // фамили€ сотрудника
	char name[STR_LEN];                                                 // им€ сотрудника
	int age;                                                            // возраст сотрудника
	double salary;                                                      // заработна€ плата
	PersonRole role;                                                    // категори€ (–уководство/“ренер)
	char title[STR_LEN];                                                // должность или лицензи€
};

struct PlayerRecord                                                     // структура бинарной записи футболиста
{
	int person_id;                                                      // уникальный номер игрока
	char surname[STR_LEN];                                              // фамили€ игрока
	char name[STR_LEN];                                                 // им€ игрока
	int age;                                                            // возраст футболиста
	int number;                                                         // игровой номер на футболке
	PersonRole role;                                                    // амплуа (¬ратарь/ѕолевой)
	double salary;                                                      // заработна€ плата
	int matches_played;                                                 // количество сыгранных матчей
	int goals;                                                          // забитые м€чи (0 дл€ вратарей)
	int assists;                                                        // голевые передачи (0 дл€ вратарей)
	int conceded_goals;                                                 // пропущенные м€чи (0 дл€ полевых)
};
#include "ClubService.h"
#include "Staff.h"
#include "FieldPlayer.h"
#include "Goalkeeper.h"
#include <fstream>
#include <iomanip>
#include <cstring>
#include <stdexcept>

void generateMatchSquad(const Queue<Person*>& list)                     // формирование заявки на матч
{
	std::ofstream outFile("match_squad.txt");                           // открытие файла заявки
	if (!outFile.is_open())
		throw std::runtime_error("Ошибка открытия файла match_squad.txt");

	int maxCount = list.getCount();
	Player** healthy = new Player * [maxCount];                           // временный массив для здоровых игроков
	int healthyCount = 0;

	item<Person*>* cur = list.getBegin();
	while (cur != nullptr)                                              // отбор доступных (нетравмированных) футболистов
	{
		Player* pl = dynamic_cast<Player*>(cur->data);
		if (pl != nullptr && !pl->getIsInjured())
		{
			healthy[healthyCount] = pl;
			healthyCount++;
		}
		cur = cur->next;
	}

	for (int i = 0; i < healthyCount - 1; i++)                          // сортировка пузырьком по убыванию рейтинга
	{
		for (int j = 0; j < healthyCount - i - 1; j++)
		{
			if (healthy[j]->calculateRating() < healthy[j + 1]->calculateRating())
			{
				Player* temp = healthy[j];
				healthy[j] = healthy[j + 1];
				healthy[j + 1] = temp;
			}
		}
	}

	outFile << std::left << std::setw(10) << "Статус" << std::setw(25) << "ФИО"
		<< std::setw(10) << "Номер" << std::setw(10) << "Рейтинг" << "\n";

	for (int i = 0; i < healthyCount && i < 18; i++)                    // запись до 18 лучших игроков в файл
	{
		const char* status = (i < 11) ? "Основа" : "Запас";             // первые 11 в основу, остальные в запас
		char fullName[FULL_NAME_LEN];                                   // буфер полного имени из Constants.h
		strcpy_s(fullName, healthy[i]->getSurname());
		strcat_s(fullName, " ");
		strcat_s(fullName, healthy[i]->getName());

		outFile << std::left << std::setw(10) << status
			<< std::setw(25) << fullName
			<< std::setw(10) << healthy[i]->getNumber()
			<< std::setw(10) << std::fixed << std::setprecision(2) << healthy[i]->calculateRating() << "\n";
	}

	delete[] healthy;                                                   // освобождение временного массива
	outFile.close();                                                    // закрытие файла
}

void saveToBinary(const Queue<Person*>& list)                           // сохранение базы в бинарные файлы
{
	std::ofstream fStaff("staff.bin", std::ios::binary | std::ios::trunc);
	std::ofstream fPlayers("players.bin", std::ios::binary | std::ios::trunc);

	if (!fStaff.is_open() || !fPlayers.is_open())                       // проверка открытия обоих потоков
		throw std::runtime_error("Ошибка открытия бинарных файлов!");

	item<Person*>* cur = list.getBegin();
	while (cur != nullptr)                                              // обход всей очереди персонала
	{
		if (Staff* st = dynamic_cast<Staff*>(cur->data))                // если сотрудник штаба
		{
			StaffRecord rec = {};                                       // упаковка данных в бинарную структуру
			rec.person_id = st->getId();
			strncpy_s(rec.surname, st->getSurname(), STR_LEN - 1);
			strncpy_s(rec.name, st->getName(), STR_LEN - 1);
			rec.age = st->getAge();
			rec.salary = st->getSalary();
			rec.role = (strcmp(st->getRole(), "Руководство") == 0) ? ROLE_MANAGEMENT : ROLE_COACH;
			strncpy_s(rec.title, st->getTitle(), STR_LEN - 1);

			fStaff.write(reinterpret_cast<char*>(&rec), sizeof(StaffRecord));
		}
		else if (Player* pl = dynamic_cast<Player*>(cur->data))         // если футболист (полевой или вратарь)
		{
			PlayerRecord rec = {};                                      // упаковка общих полей игрока
			rec.person_id = pl->getId();
			strncpy_s(rec.surname, pl->getSurname(), STR_LEN - 1);
			strncpy_s(rec.name, pl->getName(), STR_LEN - 1);
			rec.age = pl->getAge();
			rec.number = pl->getNumber();
			rec.salary = pl->getSalary();
			rec.matches_played = pl->getMatches();

			if (FieldPlayer* fp = dynamic_cast<FieldPlayer*>(pl))       // специфика полевого игрока
			{
				rec.role = ROLE_FIELD_PLAYER;
				rec.goals = fp->getGoals();
				rec.assists = fp->getAssists();
			}
			else if (Goalkeeper* gk = dynamic_cast<Goalkeeper*>(pl))    // специфика вратаря
			{
				rec.role = ROLE_GOALKEEPER;
				rec.conceded_goals = gk->getConcededGoals();
			}

			fPlayers.write(reinterpret_cast<char*>(&rec), sizeof(PlayerRecord));
		}
		cur = cur->next;
	}

	fStaff.close();                                                     // закрытие бинарных файлов
	fPlayers.close();
}

void generateFinanceReport(const Queue<Person*>& list, const ClubInfo& club) // формирование фин. отчета и контрактов
{
	std::ofstream outFile("finance_report.txt");
	if (!outFile.is_open())
		throw std::runtime_error("Ошибка открытия файла finance_report.txt");

	double totalSalary = 0.0;
	int staffCount = 0;
	int playersCount = 0;

	item<Person*>* cur = list.getBegin();
	while (cur != nullptr)                                              // подсчет общего фонда зарплат и категорий
	{
		totalSalary += cur->data->getSalary();
		if (dynamic_cast<Staff*>(cur->data))
			staffCount++;
		else if (dynamic_cast<Player*>(cur->data))
			playersCount++;

		cur = cur->next;
	}

	outFile << "=== ФИНАНСОВЫЙ ОТЧЕТ ФУТБОЛЬНОГО КЛУБА ===\n";
	outFile << "Название клуба: " << club.club_name << "\n";
	outFile << "Домашняя арена: " << club.stadium << "\n";
	outFile << "Общий годовой бюджет: " << club.total_budget << " BYN\n";
	outFile << "Суммарный фонд зарплат: " << totalSalary << " BYN\n";

	if (club.total_budget >= totalSalary)
		outFile << "Финансовый баланс: Профицит +" << (club.total_budget - totalSalary) << " BYN\n";
	else
		outFile << "Финансовый баланс: Дефицит " << (club.total_budget - totalSalary) << " BYN\n";

	outFile << "Численность персонала: " << staffCount << "\n";
	outFile << "Численность футболистов: " << playersCount << "\n\n";

	outFile << "Сотрудники и игроки с истекающими контрактами (2026 год):\n";
	cur = list.getBegin();
	while (cur != nullptr)                                              // поиск контрактов со сроком до 2026 года
	{
		if (strstr(cur->data->getContractEnd(), "2026") != nullptr)
		{
			outFile << "- " << cur->data->getSurname() << " " << cur->data->getName()
				<< " (Контракт до: " << cur->data->getContractEnd() << ")\n";
		}
		cur = cur->next;
	}

	outFile.close();                                                    // закрытие файла отчета
}

void sortByCriterion(Queue<Person*>& list, int criterion)               // многокритериальная сортировка очереди
{
	if (list.getCount() < 2)
		return;

	bool swapped;
	do
	{
		swapped = false;
		item<Person*>* cur = list.getBegin();
		while (cur->next != nullptr)
		{
			bool needSwap = false;
			Person* p1 = cur->data;
			Person* p2 = cur->next->data;

			if (criterion == 1)                                         // 1 - Сортировка по возрасту (по возрастанию)
			{
				if (p1->getAge() > p2->getAge())
					needSwap = true;
			}
			else if (criterion == 2)                                    // 2 - Сортировка по зарплате (по убыванию)
			{
				if (p1->getSalary() < p2->getSalary())
					needSwap = true;
			}
			else if (criterion == 3)                                    // 3 - Сортировка по рейтингу полезности (для игроков)
			{
				Player* pl1 = dynamic_cast<Player*>(p1);
				Player* pl2 = dynamic_cast<Player*>(p2);
				double r1 = (pl1 != nullptr) ? pl1->calculateRating() : 0.0;
				double r2 = (pl2 != nullptr) ? pl2->calculateRating() : 0.0;

				if (r1 < r2)                                            // сортировка по убыванию рейтинга
					needSwap = true;
			}

			if (needSwap)                                               // обмен указателей внутри узлов местами
			{
				cur->data = p2;
				cur->next->data = p1;
				swapped = true;
			}

			cur = cur->next;
		}
	} while (swapped);
}

void registerPlayer(Queue<Person*>& list, ClubInfo& club, Player* newPlayer) // валидация и регистрация игрока
{
	if (newPlayer == nullptr)
		throw std::invalid_argument("Передан пустой указатель на игрока!");

	if (newPlayer->getAge() < MIN_AGE || newPlayer->getAge() > MAX_AGE || // проверка возрастного ценза и номера
		newPlayer->getNumber() < MIN_NUMBER || newPlayer->getNumber() > MAX_NUMBER ||
		newPlayer->getSalary() <= 0)
	{
		throw std::invalid_argument("Некорректные данные возраста, номера или оклада!");
	}

	double currentPayroll = 0.0;
	item<Person*>* cur = list.getBegin();

	while (cur != nullptr)                                              // проверка уникальности ID, номера и подсчет ФОТ
	{
		if (cur->data->getId() == newPlayer->getId())
			throw std::runtime_error("Сотрудник с таким ID уже существует!");

		if (Player* pl = dynamic_cast<Player*>(cur->data))              // проверка занятости номера среди игроков
		{
			if (pl->getNumber() == newPlayer->getNumber())
				throw std::runtime_error("Данный игровой номер уже занят!");
		}

		currentPayroll += cur->data->getSalary();
		cur = cur->next;
	}

	if (currentPayroll + newPlayer->getSalary() > club.total_budget)    // контроль лимита бюджета клуба
		throw std::runtime_error("Превышен годовой бюджет клуба!");

	list.push_back(newPlayer);                                          // добавление проверенного игрока в очередь
	club.staff_count++;

	std::ofstream logFile("logs.txt", std::ios::app);                   // запись события в системный журнал
	if (logFile.is_open())
	{
		logFile << "Добавлен игрок: " << newPlayer->getSurname()
			<< " (ID " << newPlayer->getId() << ")\n";
		logFile.close();
	}
}
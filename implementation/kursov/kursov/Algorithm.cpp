#include "Algorithm.h"
#include "Person.h"
#include "Player.h"
#include "Constants.h"

static bool compareByRating(const Player* first, const Player* second)  // сравнение игроков по рейтингу
{
    return first->calculateRating() > second->calculateRating();
}

std::vector<Player*> Algorithm::buildMatchSquad(const Queue<Person*>& list) // отбор здоровых игроков для заявки
{
    std::vector<Player*> squad;
    for (Person* person : list)
    {
        Player* player = dynamic_cast<Player*>(person);
        if (player != nullptr && !player->getIsInjured())
            squad.push_back(player);
    }

    std::sort(squad.begin(), squad.end(), compareByRating);
    if (squad.size() > static_cast<size_t>(MAX_SQUAD_SIZE))
        squad.resize(MAX_SQUAD_SIZE);
    return squad;
}

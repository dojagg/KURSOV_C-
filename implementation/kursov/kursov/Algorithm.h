#pragma once
#include <vector>
#include <algorithm>
#include <cstddef>
#include "Queue.h"
#include "Queue.cpp"
#include "Constants.h"

class Person;
class Player;

class Algorithm                                                         // алгоритмы обработки контейнеров
{
public:
    template <class Base, class Target, class Predicate>
    static std::vector<Target*> findAll(const Queue<Base*>& list, const Predicate& predicate) // отбор подходящих объектов
    {
        std::vector<Target*> result;
        for (QueueIterator<Base*> it = list.begin(); it != list.end(); ++it)
        {
            Target* target = dynamic_cast<Target*>(*it);
            if (target != nullptr && predicate(target))
                result.push_back(target);
        }
        return result;
    }

    template <class T, class Compare>
    static void sortQueue(Queue<T>& list, const Compare& compare)       // сортировка очереди через std::vector и std::sort
    {
        std::vector<T> values;
        for (QueueIterator<T> it = list.begin(); it != list.end(); ++it)
            values.push_back(*it);

        while (list.getBegin() != nullptr)
        {
            item<T>* node = list.detach(list.getBegin());
            delete node;
        }

        std::sort(values.begin(), values.end(), compare);
        for (std::size_t i = 0; i < values.size(); ++i)
            list.push_back(values[i]);
    }

    static std::vector<Player*> buildMatchSquad(const Queue<Person*>& list); // отбор и сортировка заявки на матч
};

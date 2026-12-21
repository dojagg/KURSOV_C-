#pragma once
#include <vector>
#include "Queue.h"
#include "Queue.cpp"
#include "Constants.h"

class Person;
class Player;

class Algorithm                                                         // алгоритмы обработки контейнеров
{
public:
    template <class Base, class Target, class Predicate>
    static std::vector<Target*> findAll(const Queue<Base*>& list, const Predicate& predicate); // отбор подходящих объектов

    template <class T, class Compare>
    static void sortQueue(Queue<T>& list, const Compare& compare);      // сортировка очереди через std::vector и std::sort
};

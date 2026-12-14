#include "File.h"
#include "ClubService.h"

template <class T>
void FileTxt<T>::load(Queue<T>& list) const                           // загрузка из стартовых текстовых файлов
{
    loadFromInitText(list);
}

template <class T>
void FileTxt<T>::save(const Queue<T>& list) const                     // сохранение в стартовые текстовые файлы
{
    saveToInitText(list);
}

template <class T>
void FileBin<T>::load(Queue<T>& list) const                           // загрузка из бинарных файлов
{
    loadFromBinary(list);
}

template <class T>
void FileBin<T>::save(const Queue<T>& list) const                     // сохранение в бинарные файлы
{
    saveToBinary(list);
}

template class FileTxt<Person*>;
template class FileBin<Person*>;

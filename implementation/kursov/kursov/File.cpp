#include "File.h"
#include <cstring>

FileBase::FileBase(const char* name)                                    // инициализация имени файла
{
    this->fileName[0] = '\0';
    if (name != nullptr)
        strncpy_s(this->fileName, name, _TRUNCATE);
}

FileBase::~FileBase() {}                                                // виртуальный деструктор

const char* FileBase::getFileName() const noexcept                      // возврат имени файла
{
    return this->fileName;
}

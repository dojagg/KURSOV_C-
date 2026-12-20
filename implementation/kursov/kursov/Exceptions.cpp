#include "Exceptions.h"
#include <cstring>

Exception::Exception(int code, const char* text) : errorCode(code)      // создание базового исключения
{
    this->message[0] = '\0';
    if (text != nullptr)
        strncpy_s(this->message, text, _TRUNCATE);
}

const char* Exception::what() const noexcept                            // возврат сообщения об ошибке
{
    return this->message;
}

int Exception::getCode() const noexcept                                 // возврат кода ошибки
{
    return this->errorCode;
}

InputException::InputException(int code, const char* text, const char* fieldName) // создание исключения ввода
    : Exception(code, text)
{
    this->field[0] = '\0';
    if (fieldName != nullptr)
        strncpy_s(this->field, fieldName, _TRUNCATE);
}

const char* InputException::getField() const noexcept                   // возврат имени поля
{
    return this->field;
}

FileException::FileException(int code, const char* text, const char* fileNameValue) // создание файлового исключения
    : Exception(code, text)
{
    this->fileName[0] = '\0';
    if (fileNameValue != nullptr)
        strncpy_s(this->fileName, fileNameValue, _TRUNCATE);
}

const char* FileException::getFileName() const noexcept                 // возврат имени файла
{
    return this->fileName;
}

ContainerException::ContainerException(int code, const char* text, int indexValue) // создание исключения контейнера
    : Exception(code, text), index(indexValue)
{
}

int ContainerException::getIndex() const noexcept                       // возврат индекса элемента
{
    return this->index;
}

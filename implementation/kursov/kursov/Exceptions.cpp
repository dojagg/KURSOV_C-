#include "Exceptions.h"
#include <cstring>

InputException::InputException(int code, const char* text)            // создание исключения ввода
{
    this->errorCode = code;
    this->message[0] = '\0';
    if (text != nullptr)
        strncpy_s(this->message, text, _TRUNCATE);
}

const char* InputException::what() const noexcept                     // возврат сообщения об ошибке ввода
{
    return this->message;
}

int InputException::getCode() const noexcept                          // возврат кода ошибки ввода
{
    return this->errorCode;
}

FileException::FileException(int code, const char* text)               // создание файлового исключения
{
    this->errorCode = code;
    this->message[0] = '\0';
    if (text != nullptr)
        strncpy_s(this->message, text, _TRUNCATE);
}

const char* FileException::what() const noexcept                      // возврат сообщения о файловой ошибке
{
    return this->message;
}

int FileException::getCode() const noexcept                           // возврат кода файловой ошибки
{
    return this->errorCode;
}

ContainerException::ContainerException(int code, const char* text)     // создание исключения контейнера
{
    this->errorCode = code;
    this->message[0] = '\0';
    if (text != nullptr)
        strncpy_s(this->message, text, _TRUNCATE);
}

const char* ContainerException::what() const noexcept                 // возврат сообщения об ошибке контейнера
{
    return this->message;
}

int ContainerException::getCode() const noexcept                      // возврат кода ошибки контейнера
{
    return this->errorCode;
}

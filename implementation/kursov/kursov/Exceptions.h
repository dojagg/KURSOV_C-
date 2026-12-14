#pragma once
#include <exception>

class InputException : public std::exception                      // исключение ошибочного пользовательского ввода
{
private:
    int errorCode;                                                      // числовой код ошибки ввода
    char message[128];                                                  // текст сообщения об ошибке

public:
    InputException(int code, const char* text);                         // конструктор с кодом и сообщением
    const char* what() const noexcept override;                         // текст ошибки для вывода
    int getCode() const noexcept;                                       // получение кода ошибки
};

class FileException : public std::exception                       // исключение ошибок файлового обмена
{
private:
    int errorCode;                                                      // числовой код файловой ошибки
    char message[128];                                                  // текст сообщения об ошибке

public:
    FileException(int code, const char* text);                          // конструктор с кодом и сообщением
    const char* what() const noexcept override;                         // текст ошибки для вывода
    int getCode() const noexcept;                                       // получение кода ошибки
};

class ContainerException : public std::exception                  // исключение ошибок работы контейнера
{
private:
    int errorCode;                                                      // числовой код ошибки контейнера
    char message[128];                                                  // текст сообщения об ошибке

public:
    ContainerException(int code, const char* text);                     // конструктор с кодом и сообщением
    const char* what() const noexcept override;                         // текст ошибки для вывода
    int getCode() const noexcept;                                       // получение кода ошибки
};

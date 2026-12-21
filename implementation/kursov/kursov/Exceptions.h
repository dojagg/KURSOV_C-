#pragma once
#include <exception>

enum ErrorCode                                                          // коды ошибок программы
{
    INPUT_EMPTY = 1,                                                    // пуста€ строка ввода
    INPUT_INVALID_CHARS,                                                // недопустимые символы
    INPUT_TOO_LONG,                                                     // слишком длинна€ строка
    INPUT_INVALID_NUMBER,                                               // некорректное число
    INPUT_OUT_OF_RANGE,                                                 // значение вне диапазона
    INPUT_INVALID_DATE,                                                 // некорректна€ дата
    INPUT_INVALID_ROLE,                                                 // недопустима€ роль
    INPUT_DUPLICATE_ID,                                                 // повтор€ющийс€ ID
    INPUT_DUPLICATE_NUMBER,                                             // зан€тый игровой номер
    INPUT_BUDGET_EXCEEDED,                                              // превышен бюджет
    INPUT_NULL_ARGUMENT,                                                // нулевой указатель
    INPUT_INVALID_FORMAT,                                               // ошибка формата записи
    INPUT_EOF,                                                          // конец ввода
    FILE_OPEN = 101,                                                    // ошибка открыти€ файла
    FILE_READ,                                                          // ошибка чтени€ файла
    FILE_FORMAT,                                                        // ошибка формата файла
    FILE_WRITE,                                                         // ошибка записи файла
    CONTAINER_EMPTY_FRONT = 201,                                        // извлечение из пустого начала
    CONTAINER_EMPTY_BACK,                                               // извлечение из пустого конца
    CONTAINER_NODE_NOT_FOUND                                            // узел не принадлежит очереди
};

class Exception : public std::exception                                 // базовое исключение курсовой работы
{
protected:
    int errorCode;                                                      // числовой код ошибки
    char message[80];                                                   // текст сообщени€ об ошибке

public:
    Exception(int code, const char* text);                              // конструктор с кодом и сообщением
    const char* what() const noexcept override;                         // текст ошибки дл€ вывода
    int getCode() const noexcept;                                       // получение кода ошибки
};

class InputException : public Exception                                 // исключение ошибок пользовательского ввода
{
private:
    char field[32];                                                     // им€ пол€, где возникла ошибка

public:
    InputException(int code, const char* text, const char* fieldName = ""); // конструктор с полем
    const char* getField() const noexcept;                              // получение имени пол€
};

class FileException : public Exception                                  // исключение ошибок файлового обмена
{
private:
    char fileName[260];                                                 // им€ файла, где возникла ошибка

public:
    FileException(int code, const char* text, const char* fileNameValue = ""); // конструктор с файлом
    const char* getFileName() const noexcept;                           // получение имени файла
};

class ContainerException : public Exception                             // исключение ошибок контейнера
{
private:
    int index;                                                          // индекс проблемного элемента

public:
    ContainerException(int code, const char* text, int indexValue = -1); // конструктор с индексом
    int getIndex() const noexcept;                                      // получение индекса
};

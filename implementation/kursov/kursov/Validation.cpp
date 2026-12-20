#include "Validation.h"
#include "Exceptions.h"
#include <sstream>
#include <locale>
#include <cmath>
#include <cstring>
#include <cstdio>

namespace
{
    bool isCyrillicLetter(unsigned char c)                              // проверка русской буквы CP1251
    {
        return (c >= 0xC0 && c <= 0xFF) || c == 0xA8 || c == 0xB8;
    }

    bool isLatinLetter(unsigned char c)                                 // проверка латинской буквы
    {
        return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    }

    bool isDigit(unsigned char c)                                       // проверка десятичной цифры
    {
        return c >= '0' && c <= '9';
    }

    void checkTextBase(const char* value, int maxLen, const char* field) // общая проверка длины и пустоты
    {
        if (value == nullptr)
            throw InputException(INPUT_NULL_ARGUMENT, "Передан нулевой указатель строки", field);
        if (value[0] == '\0')
            throw InputException(INPUT_EMPTY, "Строка не может быть пустой", field);
        if (strlen(value) >= static_cast<size_t>(maxLen))
            throw InputException(INPUT_TOO_LONG, "Слишком длинная строка", field);
    }

    void checkLettersAndPunctuation(const char* value, const char* field, bool allowParentheses, bool allowDot) // общий фильтр символов
    {
        for (size_t i = 0; value[i] != '\0'; i++)
        {
            unsigned char c = static_cast<unsigned char>(value[i]);
            if (isCyrillicLetter(c) || isLatinLetter(c) || c == ' ' || c == '-')
                continue;
            if (allowParentheses && (c == '(' || c == ')'))
                continue;
            if (allowDot && c == '.')
                continue;
            throw InputException(INPUT_INVALID_CHARS, "Недопустимые символы в текстовом поле", field);
        }
    }

    bool hasLetter(const char* value)                                   // проверка наличия хотя бы одной буквы
    {
        for (size_t i = 0; value[i] != '\0'; i++)
        {
            unsigned char c = static_cast<unsigned char>(value[i]);
            if (isCyrillicLetter(c) || isLatinLetter(c))
                return true;
        }
        return false;
    }
}

namespace validation
{
    void checkId(int id, const char* field)                             // проверка идентификатора
    {
        checkRange(id, 1, MAX_ID, field);
    }

    void checkAge(int age, const char* field)                           // проверка возраста
    {
        checkRange(age, MIN_AGE, MAX_AGE, field);
    }

    void checkSalary(double salary, const char* field)                  // проверка оклада
    {
        if (!std::isfinite(salary) || salary <= 0.0)
            throw InputException(INPUT_OUT_OF_RANGE, "Оклад должен быть положительным числом", field);
    }

    void checkRange(int value, int minVal, int maxVal, const char* field) // проверка целого диапазона
    {
        if (value < minVal || value > maxVal)
        {
            char message[80] = {};
            sprintf_s(message, sizeof(message), "Значение должно быть от %d до %d", minVal, maxVal);
            throw InputException(INPUT_OUT_OF_RANGE, message, field);
        }
    }

    void checkPersonText(const char* value, const char* field)          // проверка ФИО и амплуа
    {
        checkTextBase(value, STR_LEN, field);
        int alphabet = 0;                                               // 1 - кириллица, 2 - латиница
        for (size_t i = 0; value[i] != '\0'; i++)
        {
            unsigned char c = static_cast<unsigned char>(value[i]);
            if (isCyrillicLetter(c))
            {
                if (alphabet == 2)
                    throw InputException(INPUT_INVALID_CHARS, "Нельзя смешивать алфавиты в одном поле", field);
                alphabet = 1;
            }
            else if (isLatinLetter(c))
            {
                if (alphabet == 1)
                    throw InputException(INPUT_INVALID_CHARS, "Нельзя смешивать алфавиты в одном поле", field);
                alphabet = 2;
            }
            else if (c == ' ' || c == '-')
                continue;
            else
                throw InputException(INPUT_INVALID_CHARS, "Недопустимые символы в текстовом поле", field);
        }
        if (alphabet == 0)
            throw InputException(INPUT_INVALID_CHARS, "Поле должно содержать буквы", field);
    }

    void checkTitleText(const char* value, const char* field)           // проверка должности или лицензии
    {
        checkTextBase(value, STR_LEN, field);
        checkLettersAndPunctuation(value, field, true, true);
        if (!hasLetter(value))
            throw InputException(INPUT_INVALID_CHARS, "Поле должно содержать буквы", field);

        int balance = 0;                                                // контроль скобок
        for (size_t i = 0; value[i] != '\0'; i++)
        {
            if (value[i] == '(')
                balance++;
            else if (value[i] == ')')
            {
                balance--;
                if (balance < 0)
                    throw InputException(INPUT_INVALID_CHARS, "Некорректные скобки в текстовом поле", field);
            }
        }
        if (balance != 0)
            throw InputException(INPUT_INVALID_CHARS, "Некорректные скобки в текстовом поле", field);
    }

    void checkClubText(const char* value, const char* field)            // проверка названия клуба или стадиона
    {
        checkTextBase(value, STR_LEN, field);
        checkLettersAndPunctuation(value, field, true, true);
        if (!hasLetter(value))
            throw InputException(INPUT_INVALID_CHARS, "Поле должно содержать буквы", field);
    }

    void checkAddressText(const char* value, const char* field)         // проверка адреса
    {
        checkTextBase(value, FULL_NAME_LEN, field);
        for (size_t i = 0; value[i] != '\0'; i++)
        {
            unsigned char c = static_cast<unsigned char>(value[i]);
            if (isCyrillicLetter(c) || isLatinLetter(c) || isDigit(c))
                continue;
            if (c == ' ' || c == '.' || c == ',' || c == '-' || c == '/' || c == '(' || c == ')' || c == 0xB9)
                continue;
            throw InputException(INPUT_INVALID_CHARS, "Недопустимые символы в адресе", field);
        }
        if (!hasLetter(value))
            throw InputException(INPUT_INVALID_CHARS, "Адрес должен содержать буквы", field);
    }

    void checkRole(const char* role, const char* field)                 // проверка категории сотрудника
    {
        if (role == nullptr)
            throw InputException(INPUT_NULL_ARGUMENT, "Передан нулевой указатель роли", field);
        if (strcmp(role, ROLE_MANAGEMENT_TEXT) != 0 && strcmp(role, ROLE_COACH_TEXT) != 0)
            throw InputException(INPUT_INVALID_ROLE, "Недопустимая категория сотрудника", field);
    }

    void checkDate(const char* value, const char* field)                // проверка даты ДД.ММ.ГГГГ
    {
        checkTextBase(value, STR_LEN, field);
        if (strlen(value) != 10 || value[2] != '.' || value[5] != '.')
            throw InputException(INPUT_INVALID_DATE, "Дата должна быть в формате ДД.ММ.ГГГГ", field);

        const int digitPositions[] = { 0, 1, 3, 4, 6, 7, 8, 9 };
        for (int i = 0; i < 8; i++)
        {
            if (!isDigit(static_cast<unsigned char>(value[digitPositions[i]])))
                throw InputException(INPUT_INVALID_DATE, "Дата должна быть в формате ДД.ММ.ГГГГ", field);
        }

        int day = (value[0] - '0') * 10 + (value[1] - '0');
        int month = (value[3] - '0') * 10 + (value[4] - '0');
        int year = (value[6] - '0') * 1000 + (value[7] - '0') * 100 + (value[8] - '0') * 10 + (value[9] - '0');

        if (year < 1900 || year > 2100 || month < 1 || month > 12)
            throw InputException(INPUT_INVALID_DATE, "Некорректная дата", field);

        int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
        bool isLeap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
        if (isLeap)
            daysInMonth[1] = 29;
        if (day < 1 || day > daysInMonth[month - 1])
            throw InputException(INPUT_INVALID_DATE, "Некорректная дата", field);
    }

    int parseInt(const char* text, int minVal, int maxVal, const char* field) // разбор целого числа
    {
        if (text == nullptr || text[0] == '\0')
            throw InputException(INPUT_INVALID_NUMBER, "Число не задано", field);

        std::istringstream stream(text);
        stream.imbue(std::locale::classic());
        int value = 0;
        char extra = 0;
        if (!(stream >> value) || (stream >> extra))
            throw InputException(INPUT_INVALID_NUMBER, "Введено некорректное целое число", field);
        checkRange(value, minVal, maxVal, field);
        return value;
    }

    double parseDouble(const char* text, bool mustBePositive, const char* field) // разбор дробного числа
    {
        if (text == nullptr || text[0] == '\0')
            throw InputException(INPUT_INVALID_NUMBER, "Число не задано", field);

        std::istringstream stream(text);
        stream.imbue(std::locale::classic());
        double value = 0.0;
        char extra = 0;
        if (!(stream >> value) || (stream >> extra) || !std::isfinite(value))
            throw InputException(INPUT_INVALID_NUMBER, "Введено некорректное дробное число", field);
        if (mustBePositive && value <= 0.0)
            throw InputException(INPUT_OUT_OF_RANGE, "Число должно быть положительным", field);
        return value;
    }
}

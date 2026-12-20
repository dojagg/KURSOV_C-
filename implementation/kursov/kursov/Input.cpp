#include "Input.h"
#include "Exceptions.h"

void clearInputStream()                                                 // очистка буфера ввода после ошибки
{
    std::cin.clear();
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}

bool readLine(const char* prompt, char* buffer, int maxLen)             // чтение строки с консоли
{
    while (true)
    {
        std::cout << prompt;
        if (!std::cin.getline(buffer, maxLen))
        {
            if (std::cin.eof())
            {
                std::cin.clear();
                buffer[0] = '\0';
                return false;                                           // конец ввода
            }
            std::cin.clear();
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            std::cout << "Ошибка: слишком длинная строка, повторите ввод!\n";
            continue;
        }

        size_t length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\r')
            buffer[length - 1] = '\0';                                  // удаление символа возврата каретки
        return true;
    }
}

int readIntInRange(const char* prompt, int minVal, int maxVal)         // безопасный ввод целого числа в диапазоне
{
    char line[64] = {};
    while (true)
    {
        if (!readLine(prompt, line, sizeof(line)))
            return minVal;
        try
        {
            return validation::parseInt(line, minVal, maxVal, "value");
        }
        catch (const InputException& error)
        {
            std::cout << "Ошибка: " << error.what() << "!\n";
        }
    }
}

int readIntWithBounds(const char* label, int minVal, int maxVal)        // prompt с автоматически генерируемым диапазоном
{
    char prompt[160] = {};
    sprintf_s(prompt, "%s (%d - %d): ", label, minVal, maxVal);
    return readIntInRange(prompt, minVal, maxVal);
}

double readPositiveDouble(const char* prompt)                           // безопасный ввод положительного дробного числа
{
    char line[64] = {};
    while (true)
    {
        if (!readLine(prompt, line, sizeof(line)))
            return 0.0;
        try
        {
            return validation::parseDouble(line, true, "salary");
        }
        catch (const InputException& error)
        {
            std::cout << "Ошибка: " << error.what() << "!\n";
        }
    }
}

void readNonEmptyString(const char* prompt, char* buffer, int maxLen)  // безопасный ввод непустой строки с пробелами
{
    while (true)
    {
        if (!readLine(prompt, buffer, maxLen))
            return;

        bool hasNonSpace = false;
        for (size_t i = 0; buffer[i] != '\0'; i++)
        {
            if (buffer[i] != ' ' && buffer[i] != '\t')
            {
                hasNonSpace = true;
                break;
            }
        }
        if (hasNonSpace)
            return;
        std::cout << "Ошибка: строка не может быть пустой!\n";
    }
}

void readValidatedString(const char* prompt, char* buffer, int maxLen,  // ввод строки с проверкой предметных правил
    TextValidator validator, const char* fieldName)
{
    while (true)
    {
        if (!readLine(prompt, buffer, maxLen))
            return;
        try
        {
            validator(buffer, fieldName);
            return;
        }
        catch (const InputException& error)
        {
            std::cout << "Ошибка: " << error.what() << "!\n";
        }
    }
}

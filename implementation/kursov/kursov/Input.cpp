#include "Input.h"
#include "Exceptions.h"

static bool readLine(const char* prompt, char* buffer, int maxLen)         // чтение строки с консоли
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
                return false;                                       // конец ввода
            }
            std::cin.clear();
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
            setColor(COLOR_ERROR);
            std::cout << "Ошибка: слишком длинная строка, повторите ввод!\n";
            setColor(COLOR_DEFAULT);
            continue;
        }

        size_t length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\r')
            buffer[length - 1] = '\0';                              // удаление символа возврата каретки
        return true;
    }
}

static bool readLineRest()                                                 // остаток строки после числа: только пробелы до '\n'
{
    bool clean = true;
    char c = 0;
    while (std::cin.get(c))
    {
        if (c == '\n')
            break;
        if (c != ' ' && c != '\t' && c != '\r')
            clean = false;                                          // лишние символы после числа
    }
    return clean;
}

static void skipLine()                                                     // пропуск остатка строки после ошибки
{
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}

int readIntInRange(const char* label, int minVal, int maxVal)          // ввод целого числа напрямую из потока ввода
{
    char prompt[160] = {};
    sprintf_s(prompt, "%s (%d - %d): ", label, minVal, maxVal);

    int value = 0;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value)                                          // считывание числа
        {
            if (!readLineRest())
            {
                setColor(COLOR_ERROR);
                std::cout << "Ошибка: лишние символы после числа, повторите ввод!\n";
                setColor(COLOR_DEFAULT);
                continue;
            }
            if (value >= minVal && value <= maxVal)
                return value;
            setColor(COLOR_ERROR);
            std::cout << "Ошибка: значение должно быть от " << minVal << " до " << maxVal << "!\n";
            setColor(COLOR_DEFAULT);
        }
        else
        {
            if (std::cin.eof())
            {
                std::cin.clear();
                return minVal;                                          // конец ввода
            }
            std::cin.clear();
            skipLine();
            setColor(COLOR_ERROR);
            std::cout << "Ошибка: введите целое число!\n";
            setColor(COLOR_DEFAULT);
        }
    }
}

double readPositiveDouble(const char* prompt)                           // безопасный ввод положительного дробного числа
{
    double value = 0.0;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value)                                          // число читается потоком, не строкой
        {
            if (!readLineRest())
            {
                setColor(COLOR_ERROR);
                std::cout << "Ошибка: лишние символы после числа, повторите ввод!\n";
                setColor(COLOR_DEFAULT);
                continue;
            }
            if (std::isfinite(value) && value > 0.0)
                return value;
            setColor(COLOR_ERROR);
            std::cout << "Ошибка: число должно быть положительным!\n";
            setColor(COLOR_DEFAULT);
        }
        else
        {
            if (std::cin.eof())
            {
                std::cin.clear();
                return 0.0;                                             // конец ввода
            }
            std::cin.clear();
            skipLine();
            setColor(COLOR_ERROR);
            std::cout << "Ошибка: введите дробное число!\n";
            setColor(COLOR_DEFAULT);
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
        setColor(COLOR_ERROR);
        std::cout << "Ошибка: строка не может быть пустой!\n";
        setColor(COLOR_DEFAULT);
    }
}

bool readOptionalString(const char* prompt, char* buffer, int maxLen)  // ввод строки; пустая строка (Enter) = пропуск параметра
{
    if (!readLine(prompt, buffer, maxLen))
        return false;                                                   // конец ввода
    return buffer[0] != '\0';                                           // false = параметр пропущен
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
            setColor(COLOR_ERROR);
            std::cout << "Ошибка: " << error.what() << "!\n";
            setColor(COLOR_DEFAULT);
        }
    }
}

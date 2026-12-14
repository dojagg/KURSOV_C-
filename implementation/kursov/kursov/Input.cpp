#pragma once
#include "Input.h"

void clearInputStream()                                                 // очистка буфера ввода после ошибки
{
    std::cin.clear();
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}

int readIntInRange(const char* prompt, int minVal, int maxVal)         // безопасный ввод целого числа в диапазоне
{
    int val = 0;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> val)
        {
            if (val >= minVal && val <= maxVal)
            {
                clearInputStream();
                return val;
            }
            std::cout << "Ошибка: введите число в диапазоне от "
                << minVal << " до " << maxVal << "!\n";
        }
        else
        {
            if (std::cin.eof())
                return minVal;
            std::cout << "Ошибка: некорректный ввод, повторите попытку ввода!\n";
        }
        clearInputStream();
    }
}

int readIntWithBounds(const char* label, int minVal, int maxVal)        // prompt с автоматически генерируемым диапазоном
{
    char prompt[160] = {};
    sprintf_s(prompt, "%s (%d - %d): ", label, minVal, maxVal);
    return readIntInRange(prompt, minVal, maxVal);
}

double readPositiveDouble(const char* prompt)                          // безопасный ввод положительного дробного числа
{
    double val = 0.0;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> val)
        {
            if (val > 0.0)
            {
                clearInputStream();
                return val;
            }
            std::cout << "Ошибка: число должно быть больше нуля!\n";
        }
        else
        {
            if (std::cin.eof())
                return 0.0;
            std::cout << "Ошибка: некорректный ввод, повторите попытку!\n";
        }
        clearInputStream();
    }
}

void readNonEmptyString(const char* prompt, char* buffer, int maxLen)  // безопасный ввод непустой строки с пробелами
{
    while (true)
    {
        std::cout << prompt;
        if (std::cin.getline(buffer, maxLen))
        {
            size_t len = strlen(buffer);
            bool hasNonSpace = false;
            for (size_t i = 0; i < len; i++)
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
        else
        {
            if (std::cin.eof())
                return;
            clearInputStream();
            std::cout << "Ошибка: критическая ошибка чтения строки!\n";
        }
    }
}

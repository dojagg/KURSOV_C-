#pragma once
#include <iostream>
#include <limits>
#include <cstring>
#include <cstdio>
#include <cmath>
#include "Constants.h"
#include "Validation.h"

int readIntInRange(const char* label, int minVal, int maxVal);         // ввод целого числа через поток с проверкой диапазона
double readPositiveDouble(const char* prompt);                          // безопасный ввод положительного дробного числа
void readNonEmptyString(const char* prompt, char* buffer, int maxLen);  // безопасный ввод непустой строки
bool readOptionalString(const char* prompt, char* buffer, int maxLen);  // ввод строки; пустая строка (Enter) = пропуск параметра
void readValidatedString(const char* prompt, char* buffer, int maxLen,  // ввод строки с проверкой предметных правил
    TextValidator validator, const char* fieldName);

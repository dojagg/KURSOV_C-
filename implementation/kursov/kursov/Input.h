#pragma once
#include <iostream>
#include <limits>
#include <cstring>
#include <cstdio>
#include "Constants.h"
#include "Validation.h"

void clearInputStream();                                                // очистка буфера ввода после ошибки
bool readLine(const char* prompt, char* buffer, int maxLen);            // чтение строки с консоли
int readIntInRange(const char* prompt, int minVal, int maxVal);         // безопасный ввод целого числа в диапазоне
int readIntWithBounds(const char* label, int minVal, int maxVal);       // ввод с автоматическим формированием диапазона в промпте
double readPositiveDouble(const char* prompt);                          // безопасный ввод положительного дробного числа
void readNonEmptyString(const char* prompt, char* buffer, int maxLen);  // безопасный ввод непустой строки
void readValidatedString(const char* prompt, char* buffer, int maxLen,  // ввод строки с проверкой предметных правил
    TextValidator validator, const char* fieldName);

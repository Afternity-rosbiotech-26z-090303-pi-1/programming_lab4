#include "ViewPrinter.h"
#include <iostream>
#include "Tasks.h"

using namespace std;

/// <summary>
/// Задача 3. Детектор палиндромов и анаграмм
/// Тип: Строки C-style
/// Описание: разработайте программу для анализа текстовых строк. Программа должна определять, является ли строка палиндромом, и проверять, являются ли две строки анаграммами.
/// Функционал:
/// Ввод строки с клавиатуры с ограничением длины
/// Проверка строки на палиндром (игнорируя регистр и пробелы)
/// Проверка двух строк на анаграммы
/// Реверс строки через указатели
/// Подсчет количества слов в строке
/// Поиск самого длинного слова
/// Очистка строки от небуквенных символов
/// Критерии оценки:
/// Работа со строками как с массивами char
/// Использование указателей для обработки строк
/// Реализация алгоритмов без стандартных функций
/// </summary>
void Tasks::Task3()
{
    const int capacity = 256;
    char first[capacity]{}, second[capacity]{};
    char reversed[capacity]{}, longest[capacity]{}, cleaned[capacity]{};
    int firstSymbols[capacity]{}, secondSymbols[capacity]{};
    int firstCount{}, secondCount{};

    cout << "Введите первую строку (до 255 байт, русский и английский алфавиты): ";
    if (!cin.getline(first, capacity))
    {
        ViewPrinter::Error("Строка слишком длинная или ввод завершён.\n");

        return;
    }

    cout << "Введите вторую строку для проверки анаграммы: ";
    if (!cin.getline(second, capacity))
    {
        ViewPrinter::Error("Строка слишком длинная или ввод завершён.\n");

        return;
    }

    // сравниваем коды символов без пробелов и регистра
    if (!normalize(first, firstSymbols, firstCount) ||
        !normalize(second, secondSymbols, secondCount))
    {
        ViewPrinter::Error("Некорректная кодировка UTF-8.\n");

        return;
    }

    reverseText(first, reversed);
    const int words = findWords(first, longest);

    removeNonLetters(first, cleaned);

    cout << "\nПалиндром: " << (isPalindrome(firstSymbols, firstCount) ? "да" : "нет") << '\n';
    cout << "Анаграммы: " << (areAnagrams(firstSymbols, secondSymbols, firstCount, secondCount) ? "да" : "нет") << '\n';
    cout << "Реверс: " << reversed << '\n';
    cout << "Количество слов: " << words << '\n';
    cout << "Самое длинное слово: " << longest << '\n';
    cout << "Только буквы: " << cleaned << '\n';
}

int Tasks::readSymbol(const char*& text)
{
    const unsigned char first = (unsigned char)(*text++);

    if (first < 128)
        return first;

    int length{}, value{};

    if (first >= 192 &&
        first < 224)
    {
        length = 1;
        value = first & 31;
    }
    else if (first >= 224 &&
             first < 240)
    {
        length = 2;
        value = first & 15;
    }
    else if (first >= 240 &&
             first < 248)
    {
        length = 3;
        value = first & 7;
    }
    else
        return -1;

    // собираем код символа из оставшихся байтов
    for (int i = 0; i < length; i++)
    {
        const unsigned char next = (unsigned char)(*text);

        if ((next & 192) != 128)
            return -1;

        value = (value << 6) | (next & 63);
        text++;
    }

    if ((length == 1 && value < 128) ||
        (length == 2 && value < 2048) ||
        (length == 3 && value < 65536) ||
        (value >= 0xD800 && value <= 0xDFFF) ||
        value > 0x10FFFF)
        return -1;

    return value;
}

bool Tasks::isSpace(int value)
{
    return value == ' ' || value == '\t' || value == '\r' || value == '\n';
}

bool Tasks::isLetter(int value)
{
    return (value >= 'A' && value <= 'Z') ||
        (value >= 'a' && value <= 'z') ||
        (value >= 0x410 && value <= 0x44F) ||
        value == 0x401 || value == 0x451;
}

int Tasks::lowerSymbol(int value)
{
    if ((value >= 'A' && value <= 'Z') ||
        (value >= 0x410 && value <= 0x42F))
        return value + 32;

    if (value == 0x401)
        return 0x451;

    return value;
}

bool Tasks::normalize(const char* text, int* symbols, int& count)
{
    while (*text != '\0')
    {
        const int value = readSymbol(text);

        if (value < 0)
            return false;

        if (!isSpace(value))
            *(symbols + count++) = lowerSymbol(value);
    }

    return true;
}

bool Tasks::isPalindrome(const int* symbols, int count)
{
    for (int i = 0; i < count / 2; i++)
    {
        if (*(symbols + i) != *(symbols + count - 1 - i))
            return false;
    }

    return true;
}

bool Tasks::areAnagrams(const int* first, int* second, int firstCount, int secondCount)
{
    if (firstCount != secondCount)
        return false;

    for (int i = 0; i < firstCount; i++)
    {
        bool found{};

        for (int j = 0; j < secondCount; j++)
        {
            if (*(first + i) == *(second + j))
            {
                // помечаем символ, чтобы не использовать повторно
                *(second + j) = -1;
                found = true;

                break;
            }
        }

        if (!found)
            return false;
    }

    return true;
}

void Tasks::reverseText(const char* text, char* reversed)
{
    const char* end = text;

    while (*end != '\0')
    {
        end++;
    }

    while (end > text)
    {
        const char* start = end - 1;

        // ищем начало символа, чтобы не нарушить кодировку
        while (start > text && ((unsigned char)(*start) & 192) == 128)
        {
            start--;
        }

        for (const char* current = start; current < end; current++)
        {
            *reversed++ = *current;
        }

        end = start;
    }

    *reversed = '\0';
}

int Tasks::findWords(const char* text, char* longest)
{
    int count{}, length{}, maximum{};
    const char* start = text;

    while (true)
    {
        const char* end = text;
        int value{};

        if (*text != '\0')
            value = readSymbol(text);

        if (value == 0 ||
            isSpace(value))
        {
            if (length > 0)
            {
                count++;

                if (length > maximum)
                {
                    maximum = length;
                    char* destination = longest;

                    for (const char* current = start; current < end; current++)
                    {
                        *destination++ = *current;
                    }

                    *destination = '\0';
                }
            }

            length = 0;
            start = text;

            if (value == 0)
                break;
        }
        else
            length++;
    }

    return count;
}

void Tasks::removeNonLetters(const char* text, char* cleaned)
{
    while (*text != '\0')
    {
        const char* start = text;
        const int value = readSymbol(text);

        if (isLetter(value))
        {
            for (const char* current = start; current < text; current++)
            {
                *cleaned++ = *current;
            }
        }
    }

    *cleaned = '\0';
}

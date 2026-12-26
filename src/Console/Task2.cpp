#include "ViewPrinter.h"
#include <iostream>
#include <sstream>
#include <memory>
#include <string>
#include <cmath>
#include "Tasks.h"

using namespace std;

/// <summary>
/// Задача 2. Умный калькулятор с историей операций
/// Тип: Указатели
/// Описание: создайте калькулятор, который не только выполняет операции, но и сохраняет историю вычислений.
/// Функционал:
/// Реализация арифметических операций (+, -, *, /) через указатели
/// Создание массива для хранения последних 5 операций в калькуляторе
/// Просмотр истории операций
/// Обмен значений переменных через указатели (отдельная функция, не входит в операции калькулятора)
/// Поиск минимального и максимального из чисел через указатели (отдельная функция, не входит в операции калькулятора)
/// Критерии оценки:
/// Корректное использование разыменования указателей
/// Работа с арифметикой указателей
/// Безопасное хранение истории операций
/// </summary>
void Tasks::Task2()
{
    struct Operation
    {
        double first{};
        double second{};
        char sign{};
        double result{};
    };

    const int capacity = 5;
    Operation history[capacity]{};
    int count{};
    bool firstMenu = true;

    while (true)
    {
        auto line = make_unique<string>();

        if (!firstMenu)
            cout << '\n';

        firstMenu = false;

        cout << "1. Вычислить\n2. История\n3. Обмен значений\n4. Минимум и максимум\n0. Завершить задачу\n";
        cout << "Выберите действие: ";
        if (!getline(cin, *line))
            return;

        auto input = make_unique<istringstream>(*line);
        int action{};
        char extra{};

        if (!(*input >> action) ||
            (*input >> extra) ||
            action < 0 ||
            action > 4)
        {
            ViewPrinter::Error("Неверный ввод.\n");

            continue;
        }

        if (action == 0)
            return;

        cout << '\n';

        if (action == 2)
        {
            cout << "История операций:\n";
            if (count == 0)
                cout << "История пуста.\n";

            for (int i = 0; i < count; i++)
            {
                const Operation* operation = history + i;

                cout << operation->first << ' ' << operation->sign << ' '
                    << operation->second << " = " << operation->result << '\n';
            }

            continue;
        }

        double first{}, second{};
        char sign{};

        if (action == 1)
            cout << "Введите выражение (например 5 + 2): ";
        else
            cout << "Введите два числа: ";
        if (!getline(cin, *line))
            return;

        cout << '\n';

        input = make_unique<istringstream>(*line);

        if (action == 1)
            *input >> first >> sign >> second;
        else
            *input >> first >> second;

        if (!*input ||
            (*input >> extra) ||
            !isfinite(first) ||
            !isfinite(second))
        {
            ViewPrinter::Error("Некорректные числа или выражение.\n");

            continue;
        }

        if (action == 1)
        {
            double result{};
            const double* left = &first;
            const double* right = &second;
            double* answer = &result;
            bool valid = true;

            switch (sign)
            {
                case '+': *answer = *left + *right; break;
                case '-': *answer = *left - *right; break;
                case '*': *answer = *left * *right; break;
                case '/':
                    if (*right == 0)
                        valid = false;
                    else
                        *answer = *left / *right;

                    break;
                default: valid = false; break;
            }

            if (!valid ||
                !isfinite(*answer))
            {
                ViewPrinter::Error("Недопустимая операция (деление на ноль, неверный оператор или переполнение).\n");

                continue;
            }

            // сдвигаем историю, чтобы освободить место
            if (count == capacity)
            {
                for (int i = 1; i < capacity; i++)
                {
                    *(history + i - 1) = *(history + i);
                }

                count--;
            }

            *(history + count) = {first, second, sign, result};

            cout << first << ' ' << sign << ' ' << second << " = " << result << '\n';

            count++;
        }
        else if (action == 3)
        {
            exchangeValues(&first, &second);

            cout << "После обмена: " << first << ' ' << second << '\n';
        }
        else
        {
            double minimum{}, maximum{};

            findLimits(&first, &second, &minimum, &maximum);

            cout << "Минимум: " << minimum << "\nМаксимум: " << maximum << '\n';
        }
    }
}


void Tasks::exchangeValues(double* first, double* second)
{
    const double temporary = *first;

    *first = *second;
    *second = temporary;
}

void Tasks::findLimits(const double* first, const double* second, double* minimum, double* maximum)
{
    if (*first < *second)
    {
        *minimum = *first;
        *maximum = *second;
    }
    else
    {
        *minimum = *second;
        *maximum = *first;
    }
}

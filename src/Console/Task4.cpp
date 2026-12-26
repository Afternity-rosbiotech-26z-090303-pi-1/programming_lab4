#include "ViewPrinter.h"
#include <iostream>
#include <cstdlib>
#include <sstream>
#include <memory>
#include <string>
#include <new>
#include "Tasks.h"

using namespace std;

/// <summary>
/// Задача 4. Транспонирование матрицы произвольного размера
/// Тип: Динамический массив
/// Описание: разработайте программу для работы с матрицами произвольного размера. Программа должна создавать, транспонировать и выводить матрицы.
/// Функционал:
/// Ручной ввод размеров матрицы M×N
/// Динамическое создание матрицы
/// Заполнение матрицы случайными числами
/// Вывод исходной матрицы
/// Транспонирование матрицы
/// Вывод транспонированной матрицы
/// Поиск суммы элементов каждой строки и столбца
/// Критерии оценки:
/// Корректное использование двойных указателей
/// Освобождение всей выделенной памяти
/// Эффективная работа с вложенными циклами
/// </summary>
void Tasks::Task4()
{
    int rows{}, cols{};
    char extra{};
    auto line = make_unique<string>();

    cout << "Введите количество строк и столбцов (от 1 до 100): ";
    if (!getline(cin, *line))
        return;

    auto input = make_unique<istringstream>(*line);

    if (!(*input >> rows >> cols) ||
        (*input >> extra) ||
        rows < 1 ||
        cols < 1 ||
        rows > 100 ||
        cols > 100)
    {
        ViewPrinter::Error("Некорректный размер матрицы.\n");

        return;
    }

    auto matrix = createMatrix(rows, cols);
    auto transposed = createMatrix(cols, rows);

    // освобождаем обе матрицы при сбое выделения
    if (matrix == nullptr ||
        transposed == nullptr)
    {
        deleteMatrix(matrix, rows);
        deleteMatrix(transposed, cols);

        ViewPrinter::Error("Не удалось выделить память.\n");

        return;
    }

    fillAndTranspose(matrix, transposed, rows, cols);

    cout << "\nИсходная матрица:\n";
    printMatrix(matrix, rows, cols);

    cout << "\nТранспонированная матрица:\n";
    printMatrix(transposed, cols, rows);

    cout << '\n';

    printMatrixSums(matrix, transposed, rows, cols);
    deleteMatrix(matrix, rows);
    deleteMatrix(transposed, cols);
}

int** Tasks::createMatrix(int rows, int cols)
{
    auto matrix = new (nothrow) int*[rows]{};

    if (matrix == nullptr)
        return nullptr;

    for (int i = 0; i < rows; i++)
    {
        matrix[i] = new (nothrow) int[cols]{};

        // при сбое освобождаем уже выделенные строки
        if (matrix[i] == nullptr)
        {
            deleteMatrix(matrix, rows);

            return nullptr;
        }
    }

    return matrix;
}

void Tasks::deleteMatrix(int** matrix, int rows)
{
    if (matrix == nullptr)
        return;

    for (int i = 0; i < rows; i++)
    {
        delete[] matrix[i];
    }

    delete[] matrix;
}

void Tasks::fillAndTranspose(int** matrix, int** transposed, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            matrix[i][j] = rand() % 10;
            transposed[j][i] = matrix[i][j];
        }
    }
}

void Tasks::printMatrix(int* const* matrix, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            cout << matrix[i][j] << ' ';
        }

        cout << '\n';
    }
}

void Tasks::printMatrixSums(int* const* matrix, int* const* transposed, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        int sum{};

        for (int j = 0; j < cols; j++)
        {
            sum += matrix[i][j];
        }

        cout << "Сумма строки " << i + 1 << ": " << sum << '\n';
    }

    for (int i = 0; i < cols; i++)
    {
        int sum{};

        for (int j = 0; j < rows; j++)
        {
            sum += transposed[i][j];
        }

        cout << "Сумма столбца " << i + 1 << ": " << sum << '\n';
    }
}

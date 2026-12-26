#include "ViewPrinter.h"
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <cstring>
#include <new>
#include "Tasks.h"
#include "Book.h"

using namespace std;

/// <summary>
/// Задача 5. Система управления библиотекой книг
/// Тип: Динамические строки
/// Описание: создайте систему для учета книг в библиотеке. Каждая книга имеет название, автора и год издания.
/// Функционал:
/// Динамическое создание массива структур Book
/// Добавление новой книги (название, автор, год издания)
/// Просмотр всех добавленных книг
/// Поиск книги по названию или автору
/// Вывод всех книг определенного автора
/// Удаление книги из системы
/// Сортировка книг по году издания без встроенных функций
/// Освобождение всей выделенной памяти
/// Критерии оценки:
/// Работа с массивами структур
/// Динамическое выделение памяти для строк
/// Корректное освобождение всей памяти
/// </summary>
void Tasks::Task5()
{
    int capacity = 2;
    int count{};
    bool firstMenu = true;
    auto books = new (nothrow) Book[capacity]{};

    if (books == nullptr)
    {
        ViewPrinter::Error("Не удалось выделить память.\n");

        return;
    }

    try
    {
        while (true)
        {
            int action{};

            if (!firstMenu)
                cout << '\n';

            firstMenu = false;

            cout << "1. Добавить книгу\n2. Все книги\n3. Поиск по названию или автору\n";
            cout << "4. Книги автора\n5. Удалить книгу\n6. Сортировать по году\n0. Завершить задачу\n";
            cout << "Выберите действие: ";
            if (!readLibraryNumber(action) ||
                action < 0 ||
                action > 6)
            {
                if (!cin)
                    break;

                ViewPrinter::Error("Неверный ввод.\n");

                continue;
            }

            if (action == 0)
                break;

            cout << '\n';

            switch (action)
            {
                case 1: addBook(books, count, capacity); break;
                case 2: showBooks(books, count); break;
                case 3: searchBooks(books, count, false); break;
                case 4: searchBooks(books, count, true); break;
                case 5: removeBook(books, count); break;
                case 6:
                    sortBooksByYear(books, count);

                    cout << "Книги отсортированы по году.\n";

                    break;
            }

            if (!cin)
                break;
        }
    }
    catch (const bad_alloc&)
    {
        ViewPrinter::Error("Не удалось выделить память.\n");
    }

    // сначала освобождаем строки каждой книги
    for (int i = 0; i < count; i++)
    {
        delete[] books[i].title;
        delete[] books[i].author;
    }

    delete[] books;
}

bool Tasks::readLibraryNumber(int& number)
{
    auto line = make_unique<string>();

    if (!getline(cin, *line))
        return false;

    auto input = make_unique<istringstream>(*line);
    char extra{};

    return (*input >> number) && !(*input >> extra);
}

bool Tasks::growLibrary(Book*& books, int count, int& capacity)
{
    const int newCapacity = capacity * 2;
    auto expanded = new (nothrow) Book[newCapacity]{};

    if (expanded == nullptr)
        return false;

    // копируем указатели, сами строки остаются в памяти
    for (int i = 0; i < count; i++)
    {
        expanded[i] = books[i];
    }

    delete[] books;
    books = expanded;
    capacity = newCapacity;

    return true;
}

void Tasks::addBook(Book*& books, int& count, int& capacity)
{
    auto title = make_unique<string>();
    auto author = make_unique<string>();
    int year{};

    cout << "Название: ";
    if (!getline(cin, *title))
        return;

    cout << "Автор: ";
    if (!getline(cin, *author))
        return;

    cout << "Год издания: ";
    if (!readLibraryNumber(year) ||
        year < 1 ||
        year > 9999 ||
        title->find_first_not_of(" \t") == string::npos ||
        author->find_first_not_of(" \t") == string::npos ||
        title->size() > 255 ||
        author->size() > 255)
    {
        if (cin)
            ViewPrinter::Error("Некорректные данные книги (поля до 255 байт).\n");

        return;
    }

    if (count == 1024)
    {
        ViewPrinter::Error("Библиотека заполнена.\n");

        return;
    }

    if (count == capacity &&
        !growLibrary(books, count, capacity))
    {
        ViewPrinter::Error("Не удалось выделить память.\n");

        return;
    }

    Book book{};

    book.title = new (nothrow) char[title->size() + 1];
    book.author = new (nothrow) char[author->size() + 1];
    book.year = year;

    if (book.title == nullptr ||
        book.author == nullptr)
    {
        delete[] book.title;
        delete[] book.author;

        ViewPrinter::Error("Не удалось выделить память.\n");

        return;
    }

    memcpy(book.title, title->c_str(), title->size() + 1);
    memcpy(book.author, author->c_str(), author->size() + 1);
    books[count++] = book;

    cout << "\nКнига добавлена.\n";
}

void Tasks::printBook(const Book& book, int index)
{
    cout << index + 1 << ". " << book.title << " | " << book.author << " | " << book.year << '\n';
}

void Tasks::showBooks(const Book* books, int count)
{
    if (count == 0)
        cout << "Библиотека пуста.\n";

    for (int i = 0; i < count; i++)
    {
        printBook(books[i], i);
    }
}

void Tasks::searchBooks(const Book* books, int count, bool authorOnly)
{
    auto query = make_unique<string>();

    cout << "Введите строку поиска: ";
    if (!getline(cin, *query))
        return;

    cout << '\n';

    if (query->empty())
    {
        cout << "Пустой запрос.\n";

        return;
    }

    bool found{};

    for (int i = 0; i < count; i++)
    {
        const bool titleMatches = strstr(books[i].title, query->c_str()) != nullptr;
        const bool authorMatches = strstr(books[i].author, query->c_str()) != nullptr;

        if ((!authorOnly && (titleMatches || authorMatches)) ||
            (authorOnly && strcmp(books[i].author, query->c_str()) == 0))
        {
            printBook(books[i], i);
            found = true;
        }
    }

    if (!found)
        cout << "Книги не найдены.\n";
}

void Tasks::removeBook(Book* books, int& count)
{
    for (int i = 0; i < count; i++)
    {
        printBook(books[i], i);
    }

    int index{};

    if (count > 0)
        cout << '\n';

    cout << "Введите номер книги для удаления: ";
    if (!readLibraryNumber(index) ||
        index < 1 ||
        index > count)
    {
        if (cin)
            ViewPrinter::Error("Некорректный номер книги.\n");

        return;
    }

    delete[] books[index - 1].title;
    delete[] books[index - 1].author;

    // сдвигаем книги после удаления записи
    for (int i = index; i < count; i++)
    {
        books[i - 1] = books[i];
    }

    count--;
    books[count] = {};

    cout << "\nКнига удалена.\n";
}

void Tasks::sortBooksByYear(Book* books, int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (books[j].year > books[j + 1].year)
            {
                const Book temporary = books[j];

                books[j] = books[j + 1];
                books[j + 1] = temporary;
            }
        }
    }
}

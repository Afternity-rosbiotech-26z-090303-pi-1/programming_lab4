#pragma once
#include "Book.h"

using namespace std;

class Tasks
{
public:
    void Task1();

    void Task2();

private:
    void exchangeValues(double* first, double* second);

    void findLimits(const double* first, const double* second, double* minimum, double* maximum);

public:
    void Task3();

private:
    int readSymbol(const char*& text);

    bool isSpace(int value);

    bool isLetter(int value);

    int lowerSymbol(int value);

    bool normalize(const char* text, int* symbols, int& count);

    bool isPalindrome(const int* symbols, int count);

    bool areAnagrams(const int* first, int* second, int firstCount, int secondCount);

    void reverseText(const char* text, char* reversed);

    int findWords(const char* text, char* longest);

    void removeNonLetters(const char* text, char* cleaned);

public:

    void Task4();

private:
    int** createMatrix(int rows, int cols);

    void deleteMatrix(int** matrix, int rows);

    void fillAndTranspose(int** matrix, int** transposed, int rows, int cols);

    void printMatrix(int* const* matrix, int rows, int cols);

    void printMatrixSums(int* const* matrix, int* const* transposed, int rows, int cols);

public:

    void Task5();

private:
    bool readLibraryNumber(int& number);

    bool growLibrary(Book*& books, int count, int& capacity);

    void addBook(Book*& books, int& count, int& capacity);

    void printBook(const Book& book, int index);

    void showBooks(const Book* books, int count);

    void searchBooks(const Book* books, int count, bool authorOnly);

    void removeBook(Book* books, int& count);

    void sortBooksByYear(Book* books, int count);
};

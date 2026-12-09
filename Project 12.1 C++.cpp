#include <iostream>
#include <Windows.h>
#include "binary_ops.h"

using namespace std;

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    char srcName[100];
    char evenName[100];
    char oddName[100];

    cout << "Введіть ім'я початкового файлу: ";
    cin >> srcName;
    CreateBIN(srcName);

    cout << "\n--- Початковий файл ---" << endl;
    PrintBIN(srcName);

    cout << "Введіть ім'я файлу для парних чисел: ";
    cin >> evenName;

    cout << "Введіть ім'я файлу для непарних чисел: ";
    cin >> oddName;

    if (SplitEvenOddBIN(srcName, evenName, oddName))
    {
        cout << "\n--- Результуючі файли ---" << endl;
        PrintBIN(evenName);
        PrintBIN(oddName);
    }
    else
    {
        cerr << "Помилка під час опрацювання файлів!" << endl;
    }

    return 0;
}
// Lab_10_2_B.cpp
// Єфіменко Софія
// Лабораторна робота № 10.2 (Рівень В)
// Головний модуль програми (текстове меню)
// Варіант 8

#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#if defined(_WIN32)
#include <Windows.h>
#endif

#include "student.h"
#include "io.h"
#include "sort_search.h"

using namespace std;

int main() {
#if defined(_WIN32)
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif

    int N = 5;
    cout << "Кількість студентів N = " << N << " (автоматичне заповнення)" << endl;

    Student* p = new Student[N];
    int* I = nullptr;

    // Автоматична демонстрація всіх операцій одразу після запуску
    CreateRandom(p, N);
    cout << "\n[1] Початковий масив (автозаповнення):" << endl;
    Print(p, N);

    I = IndexSort(p, N);
    cout << "\n[2] Індексне впорядкування:" << endl;
    PrintIndexSorted(p, I, N);

    Sort(p, N);
    cout << "\n[3] Фізичне впорядкування (курс зрост. -> оцінка 3-го предм. зрост. -> прізвище спад.):" << endl;
    Print(p, N);

    const Student& target = p[N / 2];
    int autoIdx = BinSearch(p, N, target.prizv, target.kurs, target.programuvannya);
    cout << "\n[4] Автоматичний бінарний пошук (" << target.prizv
         << ", курс " << target.kurs << ", оцінка 3-го предм. " << target.programuvannya << "):" << endl;
    if (autoIdx != -1) {
        cout << "  Студента ЗНАЙДЕНО під номером " << autoIdx + 1 << " у впорядкованому масиві." << endl;
    }

    int menuItem = 0;
    do {
        cout << "\n================= МЕНЮ =================" << endl;
        cout << "  [1] - Введення даних з клавіатури" << endl;
        cout << "  [2] - Вивід даних на екран" << endl;
        cout << "  [3] - Фізичне впорядкування даних" << endl;
        cout << "  [4] - Бінарний пошук студента" << endl;
        cout << "  [5] - Індексне впорядкування та вивід" << endl;
        cout << "  [6] - Нове автозаповнення випадковими даними" << endl;
        cout << "  [0] - Вихід (або просто Enter)" << endl;
        cout << "========================================" << endl;
        cout << "Ваш вибір: ";
        string choiceLine;
        if (!getline(cin, choiceLine) || choiceLine.empty()) {
            menuItem = 0;
        } else {
            try {
                menuItem = stoi(choiceLine);
            } catch (...) {
                menuItem = -1;
            }
        }

        switch (menuItem) {
        case 1:
            Create(p, N);
            break;
        case 2:
            Print(p, N);
            break;
        case 3:
            Sort(p, N);
            cout << "\nМасив успішно фізично впорядковано (курс зрост. -> оцінка 3-го предм. зрост. -> прізвище спад.):" << endl;
            Print(p, N);
            break;
        case 4: {
            string searchPrizv;
            int searchKurs, searchMark;
            cout << "\n--- Бінарний пошук студента ---" << endl;
            cout << "Введіть прізвище: ";
            getline(cin >> ws, searchPrizv);
            cout << "Введіть курс: ";
            cin >> searchKurs;
            cout << "Введіть оцінку з 3-го (профільного) предмету: ";
            cin >> searchMark;
            cin.ignore(10000, '\n');

            int foundIdx = BinSearch(p, N, searchPrizv, searchKurs, searchMark);
            if (foundIdx != -1) {
                cout << "\nСтудента ЗНАЙДЕНО під номером " << foundIdx + 1 << " у впорядкованому масиві:" << endl;
                cout << "  Прізвище:       " << p[foundIdx].prizv << endl;
                cout << "  Курс:           " << p[foundIdx].kurs << endl;
                cout << "  Спеціальність:  " << specStr[p[foundIdx].spec] << endl;
                cout << "  Оцінка 3 предм: " << p[foundIdx].programuvannya << endl;
            } else {
                cout << "\nСтудента із зазначеними даними НЕ знайдено (переконайтеся, що масив попередньо впорядковано [3])!" << endl;
            }
            break;
        }
        case 5:
            delete[] I;
            I = IndexSort(p, N);
            cout << "\nРезультат індексного впорядкування:" << endl;
            PrintIndexSorted(p, I, N);
            break;
        case 6:
            CreateRandom(p, N);
            cout << "\nМасив автоматично заповнено випадковими даними:" << endl;
            Print(p, N);
            break;
        case 0:
            cout << "\nЗавершення роботи програми." << endl;
            break;
        default:
            cout << "Помилкове значення! Виберіть номер від 0 до 6." << endl;
            break;
        }
    } while (menuItem != 0);

    delete[] I;
    delete[] p;
    return 0;
}

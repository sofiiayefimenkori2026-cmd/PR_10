// io.cpp
// Єфіменко Софія
// Лабораторна робота № 10.2 (Рівень В)
// Реалізація функцій введення та табличного виведення (9 стовпців)
// Варіант 8

#include "io.h"
#include <iostream>
#include <string>

using namespace std;

const string specStr[5] = {
    "Комп'ютерні науки",
    "Інформатика",
    "Математика та ек.",
    "Фізика та інф.",
    "Трудове навчання"
};

const string profSubjectName[5] = {
    "програмування",
    "чисельних методів",
    "педагогіки",
    "педагогіки",
    "педагогіки"
};

// Підрахунок реальної кількості символів (UTF-8) для рівного вирівнювання кирилиці
static int DisplayLen(const string& s) {
#if defined(_WIN32)
    return (int)s.length();
#else
    int len = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) len++;
    }
    return len;
#endif
}

static string PadLeft(const string& s, int width) {
    int pad = width - DisplayLen(s);
    return (pad > 0) ? (s + string(pad, ' ')) : s;
}

static string PadRight(const string& s, int width) {
    int pad = width - DisplayLen(s);
    return (pad > 0) ? (string(pad, ' ') + s) : s;
}

void Create(Student* p, const int N) {
    int ispec;
    for (int i = 0; i < N; i++) {
        cout << "\nСтудент № " << i + 1 << ":" << endl;

        cout << "  Прізвище: ";
        getline(cin >> ws, p[i].prizv);

        cout << "  Курс: ";
        cin >> p[i].kurs;

        cout << "  Спеціальність (0 - Комп'ютерні науки, 1 - Інформатика, 2 - Математика та ек., 3 - Фізика та інф., 4 - Трудове навчання): ";
        cin >> ispec;
        if (ispec < 0 || ispec > 4) ispec = 0;
        p[i].spec = (Spec)ispec;

        cout << "  Оцінка з фізики: ";
        cin >> p[i].fizyka;

        cout << "  Оцінка з математики: ";
        cin >> p[i].matematika;

        // Усі поля union (int) ділять спільну область пам'яті
        cout << "  Оцінка з " << profSubjectName[p[i].spec] << ": ";
        cin >> p[i].programuvannya;
    }
}

void PrintHeader() {
    cout << "\n" << string(101, '=') << "\n";
    cout << "| " << PadRight("№", 3)
         << " | " << PadLeft("Прізвище", 16)
         << " | " << PadRight("Курс", 4)
         << " | " << PadLeft("Спеціальність", 18)
         << " | " << PadRight("Фізика", 6)
         << " | " << PadRight("Матем.", 6)
         << " | " << PadRight("Прогр.", 6)
         << " | " << PadRight("Чис.мет.", 8)
         << " | " << PadRight("Педаг.", 6)
         << " |\n";
    cout << string(101, '-') << "\n";
}

void PrintRow(const Student& s, int rowNum) {
    int thirdMark = s.programuvannya; // зчитуємо один раз із спільної пам'яті union
    cout << "| " << PadRight(to_string(rowNum), 3)
         << " | " << PadLeft(s.prizv, 16)
         << " | " << PadRight(to_string(s.kurs), 4)
         << " | " << PadLeft(specStr[s.spec], 18)
         << " | " << PadRight(to_string(s.fizyka), 6)
         << " | " << PadRight(to_string(s.matematika), 6)
         << " | " << PadRight(s.spec == KN ? to_string(thirdMark) : "-", 6)
         << " | " << PadRight(s.spec == IN ? to_string(thirdMark) : "-", 8)
         << " | " << PadRight(s.spec > IN  ? to_string(thirdMark) : "-", 6)
         << " |\n";
}

void Print(const Student* p, const int N) {
    PrintHeader();
    for (int i = 0; i < N; i++)
        PrintRow(p[i], i + 1);
    cout << string(101, '=') << "\n";
}

void PrintIndexSorted(const Student* p, const int* I, const int N) {
    PrintHeader();
    for (int i = 0; i < N; i++)
        PrintRow(p[I[i]], i + 1);
    cout << string(101, '=') << "\n";
}

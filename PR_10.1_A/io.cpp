// io.cpp
// Єфіменко Софія
// Лабораторна робота № 10.1 (Рівень А)
// Реалізація функцій введення та виведення таблиці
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

const string subjectTitles[3] = {
    "Фізика     ",
    "Математика ",
    "Інформатика"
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

        cout << "  Оцінка з інформатики: ";
        cin >> p[i].informatyka;
    }
}

void Print(const Student* p, const int N) {
    const string eqLine(82, '=');
    const string dashLine(82, '-');

    cout << "\n" << eqLine << "\n";
    cout << "| " << PadRight("№", 3)
         << " | " << PadLeft("Прізвище", 16)
         << " | " << PadRight("Курс", 4)
         << " | " << PadLeft("Спеціальність", 18)
         << " | " << PadRight("Фізика", 6)
         << " | " << PadRight("Матем.", 6)
         << " | " << PadRight("Інформ.", 7)
         << " |\n";
    cout << dashLine << "\n";

    for (int i = 0; i < N; i++) {
        cout << "| " << PadRight(to_string(i + 1), 3)
             << " | " << PadLeft(p[i].prizv, 16)
             << " | " << PadRight(to_string(p[i].kurs), 4)
             << " | " << PadLeft(specStr[p[i].spec], 18)
             << " | " << PadRight(to_string(p[i].fizyka), 6)
             << " | " << PadRight(to_string(p[i].matematika), 6)
             << " | " << PadRight(to_string(p[i].informatyka), 7)
             << " |\n";
    }
    cout << eqLine << "\n";
}

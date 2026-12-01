// io.cpp
// Єфіменко Софія
// Лабораторна робота № 10.2 (Рівень А)
// Реалізація функцій введення та табличного виведення (7 стовпців, ширина 78)
// Варіант 8

#include "io.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

const string specStr[5] = {
    "Комп'ютерні науки",
    "Інформатика",
    "Математика та ек.",
    "Фізика та інф.",
    "Трудове навчання"
};

static bool IsCombiningMark(const string& s, size_t pos) {
    if (pos + 1 >= s.size()) return false;
    unsigned char b0 = (unsigned char)s[pos];
    unsigned char b1 = (unsigned char)s[pos + 1];
    return (b0 == 0xCC && b1 >= 0x80 && b1 <= 0xBF) ||
           (b0 == 0xCD && b1 >= 0x80 && b1 <= 0xAF);
}

static string FitCell(const string& raw, int width, bool rightAlign) {
    string out;
    int visible = 0;
    size_t i = 0;
    while (i < raw.size()) {
        unsigned char c = (unsigned char)raw[i];
        if (c == '\r' || c == '\n') { i++; continue; }
        if (c == '\t') {
            if (visible < width) { out.push_back(' '); visible++; }
            i++;
            continue;
        }
#if defined(_WIN32)
        if (visible < width) { out.push_back((char)c); visible++; }
        i++;
#else
        size_t charLen = 1;
        if ((c & 0xE0) == 0xC0) charLen = 2;
        else if ((c & 0xF0) == 0xE0) charLen = 3;
        else if ((c & 0xF8) == 0xF0) charLen = 4;
        if (i + charLen > raw.size()) charLen = raw.size() - i;

        bool comb = (charLen == 2 && IsCombiningMark(raw, i));
        if (comb) {
            if (!out.empty()) out.append(raw, i, charLen);
        } else {
            if (visible >= width) break;
            out.append(raw, i, charLen);
            visible++;
        }
        i += charLen;
#endif
    }
    int pad = width - visible;
    if (pad <= 0) return out;
    return rightAlign ? (string(pad, ' ') + out) : (out + string(pad, ' '));
}

static int ReadInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) return val;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "    Помилка: введіть ціле число!" << endl;
    }
}

void Create(Student* p, const int N) {
    for (int i = 0; i < N; i++) {
        cout << "\nСтудент № " << i + 1 << ":" << endl;

        cout << "  Прізвище: ";
        getline(cin >> ws, p[i].prizv);

        p[i].kurs = ReadInt("  Курс: ");

        int ispec = ReadInt("  Спеціальність (0 - КН, 1 - Інф., 2 - Мат. та ек., 3 - Фіз. та інф., 4 - Труд. навч.): ");
        if (ispec < 0 || ispec > 4) ispec = 0;
        p[i].spec = (Spec)ispec;

        p[i].fizyka = ReadInt("  Оцінка з фізики: ");
        p[i].matematika = ReadInt("  Оцінка з математики: ");
        p[i].informatyka = ReadInt("  Оцінка з інформатики: ");
    }
}

void CreateRandom(Student* p, const int N) {
    static const string surnames[] = {
        "Іваненко", "Петренко", "Сидоренко", "Коваль", "Шевченко",
        "Бойко", "Мельник", "Бондаренко", "Ткаченко", "Кравченко",
        "Олійник", "Мороз", "Лисенко", "Савченко", "Руденко"
    };
    const int numSurnames = sizeof(surnames) / sizeof(surnames[0]);

    srand((unsigned)time(nullptr));
    for (int i = 0; i < N; i++) {
        p[i].prizv = surnames[rand() % numSurnames];
        p[i].kurs = 1 + rand() % 5;
        p[i].spec = (Spec)(rand() % 5);
        p[i].fizyka = 2 + rand() % 4;
        p[i].matematika = 2 + rand() % 4;
        p[i].informatyka = 2 + rand() % 4;
    }
}

static const string specTable[5] = {
    "Комп. науки", "Інформатика", "Мат. та ек.", "Фіз. та інф.", "Труд. навч."
};

void PrintHeader() {
    cout << "\n" << string(64, '=') << "\n";
    cout << "| " << FitCell("№", 2, true)
         << " | " << FitCell("Прізвище", 11, false)
         << " | " << FitCell("Курс", 4, true)
         << " | " << FitCell("Спеціальність", 13, false)
         << " | " << FitCell("Фіз.", 4, true)
         << " | " << FitCell("Мат.", 4, true)
         << " | " << FitCell("Інф.", 4, true)
         << " |\n";
    cout << string(64, '-') << "\n";
}

void PrintRow(const Student& s, int rowNum) {
    cout << "| " << FitCell(to_string(rowNum), 2, true)
         << " | " << FitCell(s.prizv, 11, false)
         << " | " << FitCell(to_string(s.kurs), 4, true)
         << " | " << FitCell(specTable[s.spec], 13, false)
         << " | " << FitCell(to_string(s.fizyka), 4, true)
         << " | " << FitCell(to_string(s.matematika), 4, true)
         << " | " << FitCell(to_string(s.informatyka), 4, true)
         << " |\n";
}

void Print(const Student* p, const int N) {
    PrintHeader();
    for (int i = 0; i < N; i++)
        PrintRow(p[i], i + 1);
    cout << string(64, '=') << "\n";
}

void PrintIndexSorted(const Student* p, const int* I, const int N) {
    PrintHeader();
    for (int i = 0; i < N; i++)
        PrintRow(p[I[i]], i + 1);
    cout << string(64, '=') << "\n";
}

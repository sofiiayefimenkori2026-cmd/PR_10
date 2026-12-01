// io.h
// Єфіменко Софія
// Лабораторна робота № 10.1 (Рівень В)
// Заголовочний файл модуля введення та виведення даних
// Варіант 8

#pragma once
#include "student.h"

void Create(Student* p, const int N);
void CreateRandom(Student* p, const int N);
void Print(const Student* p, const int N);

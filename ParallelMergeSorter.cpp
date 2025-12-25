#include "ParallelMergeSorter.h"
#include <thread>
#include <algorithm>
#include <iostream>

using namespace std;

void ParallelMergeSorter::Sort(vector<int>& Array)
{
    if (Array.size() <= 1) return;

    // Создаем временный буфер один раз
    vector<int> Temp(Array.size());

    // Запускаем рекурсивную параллельную сортировку
    ParallelMergeSortRecursive(Array, Temp, 0, Array.size() - 1, 0);
}

string ParallelMergeSorter::GetName() const
{
    return "Parallel Merge Sort (Recursive)";
}

void ParallelMergeSorter::ParallelMergeSortRecursive(vector<int>& Array, vector<int>& Temp,
    int Left, int Right, int Depth)
{
    // Базовый случай
    if (Left >= Right) return;

    // Для маленьких массивов используем сортировку вставками (быстрее)
    if (Right - Left < 32)
    {
        for (int i = Left + 1; i <= Right; i++)
        {
            int key = Array[i];
            int j = i - 1;

            while (j >= Left && Array[j] > key)
            {
                Array[j + 1] = Array[j];
                j--;
            }
            Array[j + 1] = key;
        }
        return;
    }

    int Mid = Left + (Right - Left) / 2;

    // Решаем, создавать ли потоки на этом уровне
    bool UseParallel = (Depth < MAX_DEPTH) &&
        ((Right - Left + 1) > MIN_SIZE_FOR_PARALLEL);

    if (UseParallel)
    {
        // Создаем поток для левой части (как у преподавателя)
        thread LeftThread(&ParallelMergeSorter::ParallelMergeSortRecursive, this,
            ref(Array), ref(Temp), Left, Mid, Depth + 1);

        // Правую часть обрабатываем в текущем потоке
        ParallelMergeSortRecursive(Array, Temp, Mid + 1, Right, Depth + 1);

        LeftThread.join();
    }
    else
    {
        // Последовательная рекурсия
        ParallelMergeSortRecursive(Array, Temp, Left, Mid, Depth + 1);
        ParallelMergeSortRecursive(Array, Temp, Mid + 1, Right, Depth + 1);
    }

    // Проверяем, нужно ли слияние (уже отсортировано?)
    if (Array[Mid] <= Array[Mid + 1]) return;

    // Слияние
    Merge(Array, Temp, Left, Mid, Right);
}

void ParallelMergeSorter::Merge(vector<int>& Array, vector<int>& Temp,
    int Left, int Mid, int Right)
{
    // Копируем в Temp
    for (int i = Left; i <= Right; i++)
    {
        Temp[i] = Array[i];
    }

    int i = Left;
    int j = Mid + 1;
    int k = Left;

    // Оптимизированное слияние
    while (i <= Mid && j <= Right)
    {
        // Используем тернарный оператор для скорости
        Array[k++] = (Temp[i] <= Temp[j]) ? Temp[i++] : Temp[j++];
    }

    // Копируем остатки
    while (i <= Mid) Array[k++] = Temp[i++];
    while (j <= Right) Array[k++] = Temp[j++];
}
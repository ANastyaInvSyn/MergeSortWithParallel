#include "MergeSorter.h"
#include <vector>
#include <algorithm>

using namespace std;

void MergeSorter::Sort(vector<int>& Array)
{
    if (Array.size() <= 1)
    {
        return;
    }

    vector<int> Temp(Array.size());
    MergeSortOptimized(Array, Temp, 0, Array.size() - 1);
}

string MergeSorter::GetName() const
{
    return "Merge Sort (Single-threaded)";
}

void MergeSorter::MergeSortOptimized(vector<int>& Array, vector<int>& Temp,
    int Left, int Right)
{
    // Базовый случай
    if (Left >= Right)
    {
        return;
    }

    // Для маленьких массивов - сортировка выбором
    if ((Right - Left) < 32)
    {
        for (int i = Left; i <= Right; i++)
        {
            int minIdx = i;
            for (int j = i + 1; j <= Right; j++)
            {
                if (Array[j] < Array[minIdx])
                {
                    minIdx = j;
                }
            }
            if (minIdx != i)
            {
                swap(Array[i], Array[minIdx]);
            }
        }
        return;
    }

    int Mid = Left + (Right - Left) / 2;

    MergeSortOptimized(Array, Temp, Left, Mid);
    MergeSortOptimized(Array, Temp, Mid + 1, Right);

    // Если уже отсортировано
    if (Array[Mid] <= Array[Mid + 1])
    {
        return;
    }

    // Слияние
    int i = Left;
    int j = Mid + 1;

    // Копируем
    for (int k = Left; k <= Right; k++)
    {
        Temp[k] = Array[k];
    }

    // Сливаем обратно
    for (int k = Left; k <= Right; k++)
    {
        if (i > Mid)
        {
            Array[k] = Temp[j++];
        }
        else if (j > Right)
        {
            Array[k] = Temp[i++];
        }
        else if (Temp[i] <= Temp[j])
        {
            Array[k] = Temp[i++];
        }
        else
        {
            Array[k] = Temp[j++];
        }
    }
}
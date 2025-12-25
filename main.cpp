#include <iostream>
#include <chrono>
#include <vector>
#include <random>
#include <windows.h>
#include "MergeSorter.h"
#include "ParallelMergeSorter.h"

using namespace std;
using namespace chrono;

void InitArrayRandom(vector<int>& arr)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 100000);

    for (size_t i = 0; i < arr.size(); i++)
    {
        arr[i] = dist(gen);
    }
}

bool CheckSorted(const vector<int>& arr)
{
    for (size_t i = 1; i < arr.size(); i++)
    {
        if (arr[i] < arr[i - 1])
        {
            return false;
        }
    }
    return true;
}

void RunSequentialTest(const vector<int>& baseArray)
{
    cout << "Последовательная сортировка:" << endl;

    vector<int> arr = baseArray;
    MergeSorter sorter;

    auto start = steady_clock::now();
    sorter.Sort(arr);
    auto end = steady_clock::now();

    auto time = duration_cast<microseconds>(end - start).count();
    cout << "  Время: " << time << " mcs (" << time / 1000.0 << " ms)" << endl;

    if (!CheckSorted(arr))
    {
        cout << " [ERROR!]" << endl;
    }
    cout << endl;
}

void RunParallelTest(const vector<int>& baseArray)
{
    cout << "Распараллеленная сортировка:" << endl;

    long long totalTime = 0;
    long long minTime = 1000000000;
    long long maxTime = 0;

    for (int i = 0; i < 5; i++)
    {
        vector<int> arr = baseArray;
        ParallelMergeSorter sorter;

        auto start = steady_clock::now();
        sorter.Sort(arr);
        auto end = steady_clock::now();

        auto time = duration_cast<microseconds>(end - start).count();
        totalTime += time;

        if (time < minTime) minTime = time;
        if (time > maxTime) maxTime = time;

        cout << "  Время: " << (i + 1) << ": " << time << " mcs (" << time / 1000.0 << " ms)";

        if (!CheckSorted(arr))
        {
            cout << " [ERROR!]";
        }
        cout << endl;
    }
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const int SIZE = 100000;

    vector<int> baseArray(SIZE);
    InitArrayRandom(baseArray);

    RunSequentialTest(baseArray);
    RunParallelTest(baseArray);

    return 0;
}
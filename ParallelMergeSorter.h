#ifndef PARALLELMERGESORTER_H
#define PARALLELMERGESORTER_H

#include "MergeSorter.h"
#include <vector>
#include <thread>
#include <string>
#include <memory>

using namespace std;

class ParallelMergeSorter : public MergeSorter
{
public:
    void Sort(vector<int>& Array) override;

    string GetName() const override;

private:
    void ParallelMergeSortRecursive(vector<int>& Array, vector<int>& Temp,
        int Left, int Right, int Depth);

    void Merge(vector<int>& Array, vector<int>& Temp,
        int Left, int Mid, int Right);

    const int MIN_SIZE_FOR_PARALLEL = 1000;  // Минимальный размер для потоков
    const int MAX_DEPTH = 4;                 // Максимальная глубина рекурсии потоков
};

#endif
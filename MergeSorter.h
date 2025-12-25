#ifndef MERGESORTER_H
#define MERGESORTER_H

#include "Sorter.h"
#include <vector>
#include <string>

using namespace std;

class MergeSorter : public Sorter
{
public:
    void Sort(vector<int>& Array) override;

    string GetName() const override;

protected:
    void MergeSort(vector<int>& Array, int Left, int Right);

    void MergeSortOptimized(vector<int>& Array, vector<int>& Temp, int Left, int Right);

    void Merge(vector<int>& Array, int Left, int Mid, int Right);

private:
    // Оптимизация: если нужно делать временный буфер
    vector<int> _tempBuffer;
};

#endif
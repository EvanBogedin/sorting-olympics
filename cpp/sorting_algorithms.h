#ifndef SORTING_ALGORITHMS_H
#define SORTING_ALGORITHMS_H

#include <vector>

std::vector<int> bubble_sort(std::vector<int> values);
std::vector<int> quick_sort(const std::vector<int>& values);
std::vector<int> merge_sort(const std::vector<int>& values);
std::vector<int> heap_sort(std::vector<int> values);
std::vector<int> radix_sort(std::vector<int> values);

#endif

#include "sorting_algorithms.h"
#include <vector>

std::vector<int> quick_sort(const std::vector<int>& values) {
    if (values.size() <= 1) {
        return values;
    }

    const int pivot = values[values.size() / 2];
    std::vector<int> left;
    std::vector<int> middle;
    std::vector<int> right;

    for (const int value : values) {
        if (value < pivot) {
            left.push_back(value);
        } else if (value > pivot) {
            right.push_back(value);
        } else {
            middle.push_back(value);
        }
    }

    std::vector<int> sorted = quick_sort(left);
    sorted.insert(sorted.end(), middle.begin(), middle.end());
    std::vector<int> sorted_right = quick_sort(right);
    sorted.insert(sorted.end(), sorted_right.begin(), sorted_right.end());
    return sorted;
}

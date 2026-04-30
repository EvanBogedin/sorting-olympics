#include "sorting_algorithms.h"
#include <algorithm>
#include <vector>

std::vector<int> bubble_sort(std::vector<int> values) {
    const int n = static_cast<int>(values.size());

    for (int i = 0; i < n; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (values[j] > values[j + 1]) {
                std::swap(values[j], values[j + 1]);
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }

    return values;
}

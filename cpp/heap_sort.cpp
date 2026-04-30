#include "sorting_algorithms.h"
#include <algorithm>
#include <vector>

static void heapify(std::vector<int>& values, int heap_size, int root_index) {
    int largest = root_index;
    const int left = 2 * root_index + 1;
    const int right = 2 * root_index + 2;

    if (left < heap_size && values[left] > values[largest]) {
        largest = left;
    }

    if (right < heap_size && values[right] > values[largest]) {
        largest = right;
    }

    if (largest != root_index) {
        std::swap(values[root_index], values[largest]);
        heapify(values, heap_size, largest);
    }
}

std::vector<int> heap_sort(std::vector<int> values) {
    const int n = static_cast<int>(values.size());

    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify(values, n, i);
    }

    for (int i = n - 1; i > 0; --i) {
        std::swap(values[0], values[i]);
        heapify(values, i, 0);
    }

    return values;
}

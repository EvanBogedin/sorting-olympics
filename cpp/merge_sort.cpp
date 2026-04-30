#include "sorting_algorithms.h"
#include <vector>

static std::vector<int> merge(const std::vector<int>& left, const std::vector<int>& right) {
    std::vector<int> result;
    result.reserve(left.size() + right.size());

    std::size_t i = 0;
    std::size_t j = 0;

    while (i < left.size() && j < right.size()) {
        if (left[i] <= right[j]) {
            result.push_back(left[i++]);
        } else {
            result.push_back(right[j++]);
        }
    }

    while (i < left.size()) {
        result.push_back(left[i++]);
    }

    while (j < right.size()) {
        result.push_back(right[j++]);
    }

    return result;
}

std::vector<int> merge_sort(const std::vector<int>& values) {
    if (values.size() <= 1) {
        return values;
    }

    const std::size_t mid = values.size() / 2;
    const std::vector<int> left(values.begin(), values.begin() + static_cast<long>(mid));
    const std::vector<int> right(values.begin() + static_cast<long>(mid), values.end());

    return merge(merge_sort(left), merge_sort(right));
}

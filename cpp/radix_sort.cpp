#include "sorting_algorithms.h"
#include <algorithm>
#include <array>
#include <vector>

static void counting_sort_by_digit(std::vector<int>& values, int exp) {
    std::vector<int> output(values.size());
    std::array<int, 10> count{};

    for (const int value : values) {
        const int digit = (value / exp) % 10;
        ++count[digit];
    }

    for (int i = 1; i < 10; ++i) {
        count[i] += count[i - 1];
    }

    for (int i = static_cast<int>(values.size()) - 1; i >= 0; --i) {
        const int digit = (values[i] / exp) % 10;
        output[count[digit] - 1] = values[i];
        --count[digit];
    }

    values = std::move(output);
}

std::vector<int> radix_sort(std::vector<int> values) {
    if (values.empty()) {
        return values;
    }

    const int max_value = *std::max_element(values.begin(), values.end());

    for (int exp = 1; max_value / exp > 0; exp *= 10) {
        counting_sort_by_digit(values, exp);
    }

    return values;
}

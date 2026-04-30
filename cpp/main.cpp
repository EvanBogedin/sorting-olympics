#include <algorithm>
#include <array>
#include <chrono>
#include <iostream>
#include <string>
#include <vector>

constexpr const char* LANGUAGE = "C++";
constexpr const char* COLOR_LANGUAGE = "\033[1;31m";
constexpr const char* COLOR_ALGORITHM = "\033[1;36m";
constexpr const char* COLOR_TIME = "\033[1;32m";
constexpr const char* COLOR_RESET = "\033[0m";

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
    const std::vector<int> left(values.begin(), values.begin() + static_cast<std::ptrdiff_t>(mid));
    const std::vector<int> right(values.begin() + static_cast<std::ptrdiff_t>(mid), values.end());

    return merge(merge_sort(left), merge_sort(right));
}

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

template <typename Sorter>
void benchmark(const std::string& name, Sorter sorter, const std::vector<int>& source) {
    std::vector<int> input = source;
    const auto start = std::chrono::high_resolution_clock::now();
    [[maybe_unused]] auto output = sorter(input);
    const auto end = std::chrono::high_resolution_clock::now();
    const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::cout << COLOR_LANGUAGE << LANGUAGE << COLOR_RESET << " | " << COLOR_ALGORITHM << name << COLOR_RESET
              << ": " << COLOR_TIME << elapsed.count() << " ns" << COLOR_RESET << "\n";
}

int main() {
    const std::vector<int> data{170, 45, 75, 90, 802, 24, 2, 66, 11, 42, 7, 39, 58, 13, 5, 101};

    benchmark("Bubble Sort", bubble_sort, data);
    benchmark("Quick Sort", quick_sort, data);
    benchmark("Merge Sort", merge_sort, data);
    benchmark("Heap Sort", heap_sort, data);
    benchmark("Radix Sort", radix_sort, data);

    return 0;
}

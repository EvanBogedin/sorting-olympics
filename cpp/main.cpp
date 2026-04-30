#include <chrono>
#include <iostream>
#include <string>
#include <vector>

#include "sorting_algorithms.h"

constexpr const char* LANGUAGE = "C++";
constexpr const char* COLOR_LANGUAGE = "\033[1;31m";
constexpr const char* COLOR_ALGORITHM = "\033[1;36m";
constexpr const char* COLOR_TIME = "\033[1;32m";
constexpr const char* COLOR_RESET = "\033[0m";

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

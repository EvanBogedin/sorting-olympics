"""Benchmark sorting algorithm implementations in the python package."""

from __future__ import annotations

import time
from typing import Callable

from bubble_sort import bubble_sort
from heap_sort import heap_sort
from merge_sort import merge_sort
from quick_sort import quick_sort
from radix_sort import radix_sort

Sorter = Callable[[list[int]], list[int]]


def benchmark(name: str, sorter: Sorter, source: list[int]) -> None:
    input_data = source.copy()
    start = time.perf_counter_ns()
    sorter(input_data)
    elapsed = time.perf_counter_ns() - start
    print(f"{name}: {elapsed:,} ns")


def main() -> None:
    data = [170, 45, 75, 90, 802, 24, 2, 66, 11, 42, 7, 39, 58, 13, 5, 101]

    benchmark("Bubble Sort", bubble_sort, data)
    benchmark("Quick Sort", quick_sort, data)
    benchmark("Merge Sort", merge_sort, data)
    benchmark("Heap Sort", heap_sort, data)
    benchmark("Radix Sort", radix_sort, data)


if __name__ == "__main__":
    main()

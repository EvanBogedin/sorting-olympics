"""Benchmark sorting algorithm implementations in a single Python module."""

from __future__ import annotations

import time
from typing import Callable

Sorter = Callable[[list[int]], list[int]]

LANGUAGE = "Python"
COLOR_LANGUAGE = "\033[1;34m"
COLOR_ALGORITHM = "\033[1;36m"
COLOR_TIME = "\033[1;32m"
COLOR_RESET = "\033[0m"


def bubble_sort(values: list[int]) -> list[int]:
    arr = values
    n = len(arr)
    for i in range(n):
        for j in range(0, n - i - 1):
            if arr[j] > arr[j + 1]:
                arr[j], arr[j + 1] = arr[j + 1], arr[j]
    return arr


def quick_sort(values: list[int]) -> list[int]:
    arr = values
    if len(arr) <= 1:
        return arr
    pivot = arr[len(arr) // 2]
    left = [x for x in arr if x < pivot]
    middle = [x for x in arr if x == pivot]
    right = [x for x in arr if x > pivot]
    return quick_sort(left) + middle + quick_sort(right)


def merge_sort(values: list[int]) -> list[int]:
    arr = values
    if len(arr) <= 1:
        return arr
    mid = len(arr) // 2
    left = merge_sort(arr[:mid])
    right = merge_sort(arr[mid:])
    merged: list[int] = []
    i = j = 0
    while i < len(left) and j < len(right):
        if left[i] <= right[j]:
            merged.append(left[i])
            i += 1
        else:
            merged.append(right[j])
            j += 1
    merged.extend(left[i:])
    merged.extend(right[j:])
    return merged


def heap_sort(values: list[int]) -> list[int]:
    arr = values

    def heapify(n: int, i: int) -> None:
        largest = i
        left = 2 * i + 1
        right = 2 * i + 2

        if left < n and arr[left] > arr[largest]:
            largest = left
        if right < n and arr[right] > arr[largest]:
            largest = right
        if largest != i:
            arr[i], arr[largest] = arr[largest], arr[i]
            heapify(n, largest)

    n = len(arr)
    for i in range(n // 2 - 1, -1, -1):
        heapify(n, i)

    for i in range(n - 1, 0, -1):
        arr[i], arr[0] = arr[0], arr[i]
        heapify(i, 0)

    return arr


def radix_sort(values: list[int]) -> list[int]:
    arr = values

    def counting_sort(exp: int) -> None:
        n = len(arr)
        output = [0] * n
        count = [0] * 10

        for number in arr:
            index = (number // exp) % 10
            count[index] += 1

        for i in range(1, 10):
            count[i] += count[i - 1]

        for i in range(n - 1, -1, -1):
            index = (arr[i] // exp) % 10
            output[count[index] - 1] = arr[i]
            count[index] -= 1

        arr[:] = output

    max_value = max(arr)
    exp = 1
    while max_value // exp > 0:
        counting_sort(exp)
        exp *= 10
    return arr


def benchmark(name: str, sorter: Sorter, source: list[int]) -> None:
    input_data = source.copy()
    start = time.perf_counter_ns()
    sorter(input_data)
    elapsed = time.perf_counter_ns() - start
    print(
        f"{COLOR_LANGUAGE}{LANGUAGE}{COLOR_RESET} | "
        f"{COLOR_ALGORITHM}{name}{COLOR_RESET}: "
        f"{COLOR_TIME}{elapsed:,} ns{COLOR_RESET}"
    )


def main() -> None:
    data = [170, 45, 75, 90, 802, 24, 2, 66, 11, 42, 7, 39, 58, 13, 5, 101]

    benchmark("Bubble Sort", bubble_sort, data)
    benchmark("Quick Sort", quick_sort, data)
    benchmark("Merge Sort", merge_sort, data)
    benchmark("Heap Sort", heap_sort, data)
    benchmark("Radix Sort", radix_sort, data)


if __name__ == "__main__":
    main()

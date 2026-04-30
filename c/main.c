#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LANGUAGE "C"
#define COLOR_LANGUAGE "\033[1;35m"
#define COLOR_ALGORITHM "\033[1;36m"
#define COLOR_TIME "\033[1;32m"
#define COLOR_RESET "\033[0m"

static long long elapsed_ns(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) * 1000000000LL + (end.tv_nsec - start.tv_nsec);
}

static void bubble_sort(int* arr, size_t n) {
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j + 1 < n - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }
}

static int cmp_int(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    return (x > y) - (x < y);
}

static void quick_sort(int* arr, size_t n) { qsort(arr, n, sizeof(int), cmp_int); }

static void merge(int* arr, int* temp, size_t left, size_t mid, size_t right) {
    size_t i = left;
    size_t j = mid;
    size_t k = left;
    while (i < mid && j < right) temp[k++] = (arr[i] <= arr[j]) ? arr[i++] : arr[j++];
    while (i < mid) temp[k++] = arr[i++];
    while (j < right) temp[k++] = arr[j++];
    for (size_t idx = left; idx < right; idx++) arr[idx] = temp[idx];
}

static void merge_sort_impl(int* arr, int* temp, size_t left, size_t right) {
    if (right - left <= 1) return;
    size_t mid = left + (right - left) / 2;
    merge_sort_impl(arr, temp, left, mid);
    merge_sort_impl(arr, temp, mid, right);
    merge(arr, temp, left, mid, right);
}

static void merge_sort(int* arr, size_t n) {
    int* temp = (int*)malloc(n * sizeof(int));
    if (!temp) return;
    merge_sort_impl(arr, temp, 0, n);
    free(temp);
}

static void heapify(int* arr, size_t n, size_t i) {
    size_t largest = i;
    size_t left = 2 * i + 1;
    size_t right = 2 * i + 2;
    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;
    if (largest != i) {
        int t = arr[i]; arr[i] = arr[largest]; arr[largest] = t;
        heapify(arr, n, largest);
    }
}

static void heap_sort(int* arr, size_t n) {
    for (size_t i = n / 2; i > 0; i--) heapify(arr, n, i - 1);
    for (size_t i = n; i > 1; i--) {
        int t = arr[0]; arr[0] = arr[i - 1]; arr[i - 1] = t;
        heapify(arr, i - 1, 0);
    }
}

static int max_value(const int* arr, size_t n) {
    int m = arr[0];
    for (size_t i = 1; i < n; i++) if (arr[i] > m) m = arr[i];
    return m;
}

static void counting_sort(int* arr, size_t n, int exp) {
    int* output = (int*)malloc(n * sizeof(int));
    int count[10] = {0};
    if (!output) return;
    for (size_t i = 0; i < n; i++) count[(arr[i] / exp) % 10]++;
    for (int i = 1; i < 10; i++) count[i] += count[i - 1];
    for (size_t i = n; i > 0; i--) {
        int digit = (arr[i - 1] / exp) % 10;
        output[count[digit] - 1] = arr[i - 1];
        count[digit]--;
    }
    for (size_t i = 0; i < n; i++) arr[i] = output[i];
    free(output);
}

static void radix_sort(int* arr, size_t n) {
    int m = max_value(arr, n);
    for (int exp = 1; m / exp > 0; exp *= 10) counting_sort(arr, n, exp);
}

typedef void (*sort_fn)(int*, size_t);

static void benchmark(const char* name, sort_fn sorter, const int* source, size_t n) {
    int* input = (int*)malloc(n * sizeof(int));
    struct timespec start, end;
    if (!input) return;
    memcpy(input, source, n * sizeof(int));
    clock_gettime(CLOCK_MONOTONIC, &start);
    sorter(input, n);
    clock_gettime(CLOCK_MONOTONIC, &end);
    printf("%s%s%s | %s%s%s: %s%lld ns%s\n", COLOR_LANGUAGE, LANGUAGE, COLOR_RESET, COLOR_ALGORITHM,
           name, COLOR_RESET, COLOR_TIME, elapsed_ns(start, end), COLOR_RESET);
    free(input);
}

int main(void) {
    const int data[] = {170, 45, 75, 90, 802, 24, 2, 66, 11, 42, 7, 39, 58, 13, 5, 101};
    const size_t n = sizeof(data) / sizeof(data[0]);

    benchmark("Bubble Sort", bubble_sort, data, n);
    benchmark("Quick Sort", quick_sort, data, n);
    benchmark("Merge Sort", merge_sort, data, n);
    benchmark("Heap Sort", heap_sort, data, n);
    benchmark("Radix Sort", radix_sort, data, n);
    return 0;
}

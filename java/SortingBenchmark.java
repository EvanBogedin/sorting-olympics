import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;

public final class SortingBenchmark {
    private static final String LANGUAGE = "Java";
    private static final String COLOR_LANGUAGE = "\u001B[1;35m";
    private static final String COLOR_ALGORITHM = "\u001B[1;36m";
    private static final String COLOR_TIME = "\u001B[1;32m";
    private static final String COLOR_RESET = "\u001B[0m";

    private SortingBenchmark() {
    }

    @FunctionalInterface
    private interface InPlaceSorter {
        void sort(List<Integer> values);
    }

    @FunctionalInterface
    private interface ReturningSorter {
        List<Integer> sort(List<Integer> values);
    }

    public static void main(String[] args) {
        List<Integer> data = Arrays.asList(170, 45, 75, 90, 802, 24, 2, 66, 11, 42, 7, 39, 58, 13, 5, 101);

        benchmarkInPlace("Bubble Sort", SortingBenchmark::bubbleSort, data);
        benchmarkReturning("Quick Sort", SortingBenchmark::quickSort, data);
        benchmarkReturning("Merge Sort", SortingBenchmark::mergeSort, data);
        benchmarkInPlace("Heap Sort", SortingBenchmark::heapSort, data);
        benchmarkInPlace("Radix Sort", SortingBenchmark::radixSort, data);
    }

    private static void bubbleSort(List<Integer> values) {
        int n = values.size();
        for (int i = 0; i < n; i++) {
            boolean swapped = false;
            for (int j = 0; j < n - i - 1; j++) {
                if (values.get(j) > values.get(j + 1)) {
                    int temp = values.get(j);
                    values.set(j, values.get(j + 1));
                    values.set(j + 1, temp);
                    swapped = true;
                }
            }
            if (!swapped) {
                return;
            }
        }
    }

    private static List<Integer> quickSort(List<Integer> values) {
        if (values.size() <= 1) {
            return new ArrayList<>(values);
        }

        int pivot = values.get(values.size() / 2);
        List<Integer> left = new ArrayList<>();
        List<Integer> middle = new ArrayList<>();
        List<Integer> right = new ArrayList<>();

        for (int value : values) {
            if (value < pivot) {
                left.add(value);
            } else if (value > pivot) {
                right.add(value);
            } else {
                middle.add(value);
            }
        }

        List<Integer> sorted = new ArrayList<>();
        sorted.addAll(quickSort(left));
        sorted.addAll(middle);
        sorted.addAll(quickSort(right));
        return sorted;
    }

    private static List<Integer> mergeSort(List<Integer> values) {
        if (values.size() <= 1) {
            return new ArrayList<>(values);
        }

        int mid = values.size() / 2;
        List<Integer> left = mergeSort(values.subList(0, mid));
        List<Integer> right = mergeSort(values.subList(mid, values.size()));
        return merge(left, right);
    }

    private static List<Integer> merge(List<Integer> left, List<Integer> right) {
        List<Integer> result = new ArrayList<>(left.size() + right.size());
        int i = 0;
        int j = 0;

        while (i < left.size() && j < right.size()) {
            if (left.get(i) <= right.get(j)) {
                result.add(left.get(i++));
            } else {
                result.add(right.get(j++));
            }
        }

        while (i < left.size()) {
            result.add(left.get(i++));
        }

        while (j < right.size()) {
            result.add(right.get(j++));
        }

        return result;
    }

    private static void heapSort(List<Integer> values) {
        int n = values.size();

        for (int i = n / 2 - 1; i >= 0; i--) {
            heapify(values, n, i);
        }

        for (int i = n - 1; i > 0; i--) {
            int temp = values.get(0);
            values.set(0, values.get(i));
            values.set(i, temp);
            heapify(values, i, 0);
        }
    }

    private static void heapify(List<Integer> values, int heapSize, int rootIndex) {
        int largest = rootIndex;
        int left = 2 * rootIndex + 1;
        int right = 2 * rootIndex + 2;

        if (left < heapSize && values.get(left) > values.get(largest)) {
            largest = left;
        }

        if (right < heapSize && values.get(right) > values.get(largest)) {
            largest = right;
        }

        if (largest != rootIndex) {
            int temp = values.get(rootIndex);
            values.set(rootIndex, values.get(largest));
            values.set(largest, temp);
            heapify(values, heapSize, largest);
        }
    }

    private static void radixSort(List<Integer> values) {
        if (values.isEmpty()) {
            return;
        }

        int max = values.stream().max(Integer::compareTo).orElse(0);

        for (int exp = 1; max / exp > 0; exp *= 10) {
            countingSortByDigit(values, exp);
        }
    }

    private static void countingSortByDigit(List<Integer> values, int exp) {
        int n = values.size();
        int[] output = new int[n];
        int[] count = new int[10];

        for (int value : values) {
            int digit = (value / exp) % 10;
            count[digit]++;
        }

        for (int i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }

        for (int i = n - 1; i >= 0; i--) {
            int value = values.get(i);
            int digit = (value / exp) % 10;
            output[count[digit] - 1] = value;
            count[digit]--;
        }

        for (int i = 0; i < n; i++) {
            values.set(i, output[i]);
        }
    }

    private static void benchmarkInPlace(String name, InPlaceSorter sorter, List<Integer> source) {
        List<Integer> input = new ArrayList<>(source);
        long start = System.nanoTime();
        sorter.sort(input);
        long elapsed = System.nanoTime() - start;
        System.out.printf(
                "%s%s%s | %s%s%s: %s%,d ns%s%n",
                COLOR_LANGUAGE,
                LANGUAGE,
                COLOR_RESET,
                COLOR_ALGORITHM,
                name,
                COLOR_RESET,
                COLOR_TIME,
                elapsed,
                COLOR_RESET);
    }

    private static void benchmarkReturning(String name, ReturningSorter sorter, List<Integer> source) {
        List<Integer> input = new ArrayList<>(source);
        long start = System.nanoTime();
        List<Integer> output = sorter.sort(input);
        long elapsed = System.nanoTime() - start;
        System.out.printf(
                "%s%s%s | %s%s%s: %s%,d ns%s%n",
                COLOR_LANGUAGE,
                LANGUAGE,
                COLOR_RESET,
                COLOR_ALGORITHM,
                name,
                COLOR_RESET,
                COLOR_TIME,
                elapsed,
                COLOR_RESET);

        if (output.isEmpty()) {
            System.out.println("Output is empty.");
        }
    }
}

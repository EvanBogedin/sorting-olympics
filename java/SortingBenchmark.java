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

        benchmarkInPlace("Bubble Sort", BubbleSort::bubbleSort, data);
        benchmarkReturning("Quick Sort", QuickSort::quickSort, data);
        benchmarkReturning("Merge Sort", MergeSort::mergeSort, data);
        benchmarkInPlace("Heap Sort", HeapSort::heapSort, data);
        benchmarkInPlace("Radix Sort", RadixSort::radixSort, data);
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

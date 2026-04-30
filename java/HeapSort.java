import java.util.List;

public final class HeapSort {
    private HeapSort() {
        // Utility class
    }

    public static void heapSort(List<Integer> values) {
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
}

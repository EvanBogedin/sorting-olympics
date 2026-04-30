import java.util.List;

public final class RadixSort {
    private RadixSort() {
        // Utility class
    }

    public static void radixSort(List<Integer> values) {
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
}

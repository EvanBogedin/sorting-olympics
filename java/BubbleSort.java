import java.util.List;

public final class BubbleSort {
    private BubbleSort() {
        // Utility class
    }

    public static void bubbleSort(List<Integer> values) {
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
}

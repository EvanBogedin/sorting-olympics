import java.util.ArrayList;
import java.util.List;

public final class MergeSort {
    private MergeSort() {
        // Utility class
    }

    public static List<Integer> mergeSort(List<Integer> values) {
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
}

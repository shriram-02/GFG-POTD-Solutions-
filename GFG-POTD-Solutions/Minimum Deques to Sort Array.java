import java.util.*;

class Solution {
    public int minDeques(int[] arr) {
        int n = arr.length;
        int[] sorted = arr.clone();
        Arrays.sort(sorted);

        TreeSet<Integer> seen = new TreeSet<>();
        int[] left = new int[n];
        Arrays.fill(left, -1);

        for (int x : arr) {
            int r = Arrays.binarySearch(sorted, x);
            Integer lo = seen.lower(r);
            Integer hi = seen.higher(r);

            if (lo != null && hi != null) {
                int right = hi - 1;
                left[right] = Math.max(left[right], lo);
            }

            seen.add(r);
        }

        int count = 1;
        int lastCut = -1;

        for (int i = 0; i < n; i++) {
            if (left[i] > lastCut) {
                count++;
                lastCut = i;
            }
        }

        return count;
    }
}
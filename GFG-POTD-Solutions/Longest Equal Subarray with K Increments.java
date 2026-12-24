class Solution {
    public int longestEqualK(int[] arr, int k) {
        int n = arr.length;
        int left = 0, maxLength = 0;
        long sum = 0;

        Deque<Integer> dq = new ArrayDeque<>();

        for (int right = 0; right < n; right++) {
            sum += arr[right];

            // Maintain monotonic decreasing deque
            while (!dq.isEmpty() && dq.peekLast() < arr[right]) {
                dq.pollLast();
            }
            dq.offerLast(arr[right]);

            // Shrink window if required increments exceed k
            while ((long)dq.peekFirst() * (right - left + 1) - sum > k) {
                sum -= arr[left];

                if (arr[left] == dq.peekFirst()) {
                    dq.pollFirst();
                }

                left++;
            }

            // Update maximum subarray length
            maxLength = Math.max(maxLength, right - left + 1);
        }

        return maxLength;
    }
}
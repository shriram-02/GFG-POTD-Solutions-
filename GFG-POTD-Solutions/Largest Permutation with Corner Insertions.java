class Solution {
    public ArrayList<Integer> largestPermutation(int[] arr) {
        Deque<Integer> dq = new ArrayDeque<>();

        // Traverse the array from left to right
        for (int x : arr) {

            // Insert at the front if the deque is empty
            // or the current element is greater than or equal to the front
            if (dq.isEmpty() || x >= dq.peekFirst()) {
                dq.addFirst(x);
            }
            // Otherwise, insert at the back
            else {
                dq.addLast(x);
            }
        }

        // Convert the deque into a list and return it
        return new ArrayList<>(dq);
    }
}
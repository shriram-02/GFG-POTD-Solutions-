class Solution {
    public int minSubsets(int[] arr) {
        HashMap<Integer, Integer> map = new HashMap<>();

        int max = 0;

        for (int num : arr) {
            int count = map.getOrDefault(num, 0) + 1;
            map.put(num, count);
            max = Math.max(max, count);
        }

        return max;
    }
}
class Solution {
    public int[] bitonicArray(int n, int l, int r) {
        long range = (long) r - l + 1;

        if (range < 2 || n > 2 * range - 1) {
            return new int[]{-1};
        }

        int[] ans = new int[n];

        int dec = (int) Math.min(range - 1, n - 2);
        int inc = n - dec - 1;

        int start = r - inc;

        for (int i = 0; i <= inc; i++) {
            ans[i] = start + i;
        }

        for (int i = inc + 1; i < n; i++) {
            ans[i] = r - (i - inc);
        }

        return ans;
    }
}
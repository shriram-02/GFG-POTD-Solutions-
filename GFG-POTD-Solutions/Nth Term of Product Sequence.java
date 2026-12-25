class Solution {
    public int findNthTerm(int n, int[] arr) {
        long MOD = 1000000007L;

        int k = arr.length;

        long[] dp = new long[n + 1];
        long[] inv = new long[n + 1];

        long prod = 1;
        long invProd = 1;

        for (int i = 0; i < k; i++) {
            dp[i] = arr[i] % MOD;
            inv[i] = pow(dp[i], MOD - 2, MOD);

            prod = (prod * dp[i]) % MOD;
            invProd = (invProd * inv[i]) % MOD;
        }

        for (int i = k; i <= n; i++) {
            dp[i] = prod;
            inv[i] = invProd;

            prod = (prod * inv[i - k]) % MOD;
            prod = (prod * dp[i]) % MOD;

            invProd = (invProd * dp[i - k]) % MOD;
            invProd = (invProd * inv[i]) % MOD;
        }

        return (int) dp[n];
    }

    long pow(long a, long b, long mod) {
        long res = 1;

        while (b > 0) {
            if ((b & 1) == 1) {
                res = (res * a) % mod;
            }

            a = (a * a) % mod;
            b >>= 1;
        }

        return res;
    }
}
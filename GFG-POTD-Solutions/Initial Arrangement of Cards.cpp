class Solution {
  public:
    // Find the (rank + 1)-th available position using binary lifting.
    int kth(int rank, int n, int LOG, vector<int>& bit) {
        int pos = 0, rem = rank + 1;

        for (int b = LOG; b >= 0; b--) {
            int np = pos + (1LL << b);

            if (np <= n && bit[np] < rem) {
                pos = np;
                rem -= bit[np];
            }
        }

        return pos + 1;
    }

    vector<int> rotation(int n) {
        vector<int> bit(n + 1, 0), ans(n);

        // Initialize the Fenwick Tree with all positions available.
        for (int i = 1; i <= n; i++) {
            bit[i]++;
            int j = i + (i & -i);
            if (j <= n)
                bit[j] += bit[i];
        }

        int LOG = 1;
        while ((1LL << LOG) <= n)
            LOG++;

        int s = n, cur = 0;

        // Assign cards in the order in which they must be removed.
        for (int k = 1; k <= n; k++) {

            // Find the position that reaches the front after k rotations.
            int r = (cur + k) % s;
            int p = kth(r, n, LOG, bit);

            ans[p - 1] = k;

            // Remove the assigned position from the Fenwick Tree.
            for (int i = p; i <= n; i += i & -i)
                bit[i]--;

            s--;

            // Update the rank of the new front card.
            if (s > 0)
                cur = r % s;
        }

        return ans;
    }
};
class Solution {
public:
    int countPaths(vector<vector<int>>& adj, int u, int v) {
        const int MOD = 1e9 + 7;
        int n = adj.size();

        vector<int> indegree(n, 0);
        for (int i = 0; i < n; i++) {
            for (int x : adj[i]) {
                indegree[x]++;
            }
        }

        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<long long> dp(n, 0);
        dp[u] = 1;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            for (int x : adj[node]) {
                dp[x] = (dp[x] + dp[node]) % MOD;

                if (--indegree[x] == 0)
                    q.push(x);
            }
        }

        return dp[v];
    }
};
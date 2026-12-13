
class Solution {
  public:
    int longestCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> vis(n, 0);
        int ans = -1;

        for (int i = 0; i < n; i++) {
            if (vis[i]) continue;

            unordered_map<int, int> mp;
            int node = i, step = 0;

            while (node != -1 && !vis[node]) {
                vis[node] = 1;
                mp[node] = step++;

                if (adj[node].empty()) {
                    node = -1;
                    break;
                }

                node = adj[node][0];
            }

            if (node != -1 && mp.find(node) != mp.end()) {
                ans = max(ans, step - mp[node]);
            }
        }

        return ans;
    }
};

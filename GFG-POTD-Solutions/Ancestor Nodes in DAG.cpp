class Solution {
  public:
    vector<vector<int>> findAncestors(vector<vector<int>> &adj) {
        int V = adj.size();
        vector<vector<int>> ans(V);

        for (int i = 0; i < V; i++) {
            vector<bool> vis(V, false);
            queue<int> q;

            q.push(i);
            vis[i] = true;

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                for (int v : adj[u]) {
                    if (!vis[v]) {
                        vis[v] = true;
                        q.push(v);
                        ans[v].push_back(i);
                    }
                }
            }
        }

        return ans;
    }
};
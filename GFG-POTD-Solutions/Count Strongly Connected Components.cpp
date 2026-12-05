class Solution {
  public:
    int countSCC(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<bool> vis(V, false);
        stack<int> st;

        function<void(int)> dfs1 = [&](int node) {
            vis[node] = true;

            for (int it : adj[node]) {
                if (!vis[it])
                    dfs1(it);
            }

            st.push(node);
        };

        for (int i = 0; i < V; i++) {
            if (!vis[i])
                dfs1(i);
        }

        vector<vector<int>> transpose(V);

        for (int i = 0; i < V; i++) {
            for (int it : adj[i]) {
                transpose[it].push_back(i);
            }
        }

        fill(vis.begin(), vis.end(), false);

        function<void(int)> dfs2 = [&](int node) {
            vis[node] = true;

            for (int it : transpose[node]) {
                if (!vis[it])
                    dfs2(it);
            }
        };

        int count = 0;

        while (!st.empty()) {
            int node = st.top();
            st.pop();

            if (!vis[node]) {
                count++;
                dfs2(node);
            }
        }

        return count;
    }
};
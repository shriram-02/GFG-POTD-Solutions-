class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {
        int V = adj.size();

        priority_queue<pair<int, int>,
                       vector<pair<int, int>>,
                       greater<pair<int, int>>> pq;

        vector<int> vis(V, 0);
        int sum = 0;

        pq.push({0, 0});

        while (!pq.empty()) {
            auto it = pq.top();
            pq.pop();

            int wt = it.first;
            int node = it.second;

            if (vis[node]) continue;

            vis[node] = 1;
            sum += wt;

            for (auto edge : adj[node]) {
                int adjNode = edge[0];
                int edW = edge[1];

                if (!vis[adjNode]) {
                    pq.push({edW, adjNode});
                }
            }
        }

        return sum;
    }
};
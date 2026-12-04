class Solution {
  public:
    bool isCyclic(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<int> indegree(V, 0);
        queue<int> q;

        for (int i = 0; i < V; i++) {
            for (int node : adj[i]) {
                indegree[node]++;
            }
        }

        for (int i = 0; i < V; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        int count = 0;

        while (!q.empty()) {
            int node = q.front();
            q.pop();
            count++;

            for (int adjNode : adj[node]) {
                indegree[adjNode]--;

                if (indegree[adjNode] == 0) {
                    q.push(adjNode);
                }
            }
        }

        return count != V;
    }
};